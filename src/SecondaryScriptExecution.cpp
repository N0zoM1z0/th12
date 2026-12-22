#include "SecondaryScriptInterpreter.hpp"
#include "AngleMath.hpp"

// Natural TH11 implementation adapted to the independently reviewed TH12
// opcode table, three-word call metadata and actual math operand contracts.
namespace
{
__forceinline unsigned char *Payload(SecondaryInstruction *instruction)
{ return reinterpret_cast<unsigned char *>(instruction) + sizeof(*instruction); }
// Pinned VC9/x86 lowers the variable count to the target hardware-masked CL shift.
__forceinline unsigned int ReferenceMask(int index) { return 1u << index; }
__forceinline int Add(int a, int b) { return static_cast<int>(static_cast<unsigned int>(a) + b); }

// The timed-jump payload contains a signed displacement from the
// instruction start, followed by the new signed script time.
struct TimedJumpArguments
{
    int displacement;
    int time;
};
typedef char TimedJumpArgumentsSize[(sizeof(TimedJumpArguments)==8)?1:-1];
}

inline int __stdcall PopValue(SecondaryStack *stack, char requested, void *output)
{
    if (stack->top - 4 < 0) return -1;
    stack->top -= 4;
    SecondaryValue *value = static_cast<SecondaryValue *>(output);
    value->bits = *reinterpret_cast<unsigned int *>(stack->data + stack->top);
    if (requested)
    {
        stack->top -= 4;
        char type = static_cast<char>(stack->data[stack->top]);
        if (type != 'f')
        {
            if (type == 'i' && requested == 'f') value->real = static_cast<float>(value->integer);
        }
        else if (requested == 'i') value->integer = static_cast<int>(value->real);
    }
    return 0;
}

namespace
{
__forceinline bool PopRaw(SecondaryStack *stack, void *output)
{ return PopValue(stack, 0, output) == 0; }
__forceinline bool PopInt(SecondaryStack *stack, int *output)
{ return PopValue(stack, 'i', output) == 0; }
__forceinline bool PopFloat(SecondaryStack *stack, float *output)
{ return PopValue(stack, 'f', output) == 0; }
__forceinline void PushRaw(SecondaryStack *stack, unsigned int value)
{
    if (Add(stack->top, 4) < 4096)
    {
        *reinterpret_cast<unsigned int *>(stack->data + stack->top) = value;
        stack->top = Add(stack->top, 4);
    }
}
__forceinline void PushInt(SecondaryStack *stack, int value)
{ PushSecondaryValue(stack, 'i', &value); }
__forceinline void PushFloat(SecondaryStack *stack, float value)
{ PushSecondaryValue(stack, 'f', &value); }
}

namespace
{

// Multiplication, division and remainder consume the converted left value
// directly and replace its original word only when publishing the result.
__forceinline int PopIntOperand(SecondaryStack *stack, int &value)
{
    if (stack->top - 4 >= 0)
    {
        stack->top -= 4;
        SecondaryValue *word = reinterpret_cast<SecondaryValue *>(&value);
        word->bits = *reinterpret_cast<unsigned int *>(stack->data + stack->top);
        stack->top -= 4;
        if (stack->data[stack->top] == 'f')
            return static_cast<int>(word->real);
    }
    return value;
}

// Each operation owns its operand temporaries, as in the native dispatch arms.
template<int Op> __forceinline void IntegerOperation(SecondaryStack *stack)
{
    int right, left;
    PopInt(stack, &right);
    int operand;
    if (Op == 54 || Op == 56 || Op == 58) operand = PopIntOperand(stack, left);
    else { PopInt(stack, &left); operand = left; }
    // Native arithmetic pushes the updated left operand; predicates/bitwise
    // operations publish a distinct result object.
    if (Op <= 58)
    {
        if (Op == 50) left = Add(operand, right);
        else if (Op == 52) left = static_cast<int>(static_cast<unsigned int>(operand) - right);
        else if (Op == 54) left = static_cast<int>(static_cast<unsigned int>(operand) * right);
        else if (Op == 56) left = operand / right;
        else if (Op == 58) left = operand % right;
        PushSecondaryValue(stack, 'i', &left);
    }
    else
    {
        int result;
        if (Op == 59) result = left == right;
        else if (Op == 61) result = left != right;
        else if (Op == 63) result = left < right;
        else if (Op == 65) result = left <= right;
        else if (Op == 67) result = left > right;
        else if (Op == 69) result = left >= right;
        else if (Op == 73) result = left || right;
        else if (Op == 74) result = left && right;
        else if (Op == 75) result = left ^ right;
        else if (Op == 76) result = left | right;
        else result = left & right;
        PushSecondaryValue(stack, 'i', &result);
    }
}
template<int Op> __forceinline void FloatOperation(SecondaryStack *stack)
{
    float right, left;
    PopFloat(stack, &right);
    PopFloat(stack, &left);
    if (Op == 51) PushFloat(stack, left + right);
    else if (Op == 55) PushFloat(stack, left * right);
    else if (Op == 60) PushInt(stack, left == right);
    else if (Op == 62) PushInt(stack, left != right);
    else if (Op == 64) PushInt(stack, left < right);
    else if (Op == 66) PushInt(stack, left <= right);
    else if (Op == 68) PushInt(stack, left > right);
    else PushInt(stack, left >= right);
}
__forceinline int TraceIntegerValue(SecondaryVm *self,
    SecondaryInstruction *instruction, int argument, int literal)
{
    if (instruction->references & ReferenceMask(argument))
        return ReadSecondaryIntReference(self, literal);
    return literal;
}
__forceinline float TraceRealValue(SecondaryVm *self,
    SecondaryInstruction *instruction, int argument, float literal)
{
    if (instruction->references & ReferenceMask(argument))
        return ReadSecondaryFloatReference(self, literal);
    return literal;
}
// Each coordinate is received as a float and widened before squaring.
__forceinline float SquaredLength(float x, float y)
{
    const double wideY = y;
    const double wideX = x;
    return static_cast<float>(wideX * wideX + wideY * wideY);
}
// The native trace arm first separates the output format, then the stored value type.
template<bool RealOutput> __forceinline void TraceArgument(SecondaryVm *self,
    int argument, int typeOffset, int valueWord)
{
    // Each argument samples the live instruction before any reference callback.
    SecondaryInstruction *instruction = self->instruction;
    int length = *reinterpret_cast<int *>(Payload(instruction));
    // Select the stored type at the byte offset before reading the value word.
    char type = reinterpret_cast<char *>(Payload(instruction))[typeOffset + length + 4];
    if (type == 'f' || type == 'g')
    {
        const int wordIndex = length / 4 + valueWord;
        const float real = TraceRealValue(self, instruction, argument,
            reinterpret_cast<SecondaryValue *>(instruction)[wordIndex].real);
        if (RealOutput) TraceSecondaryScript(static_cast<double>(real));
        else TraceSecondaryScript(static_cast<int>(real));
    }
    else
    {
        const int wordIndex = length / 4 + valueWord;
        const int integer = TraceIntegerValue(self, instruction, argument,
            reinterpret_cast<SecondaryValue *>(instruction)[wordIndex].integer);
        if (RealOutput) TraceSecondaryScript(static_cast<double>(integer));
        else TraceSecondaryScript(integer);
    }
}
__forceinline void TraceInstruction(SecondaryVm *self, SecondaryInstruction *instruction)
{
    // Keep scanning this format even if an argument callback replaces the live cursor.
    const char *cursor = reinterpret_cast<const char *>(Payload(instruction) + 4);
    char *scratch = static_cast<char *>(malloc(1024));
    scratch[0] = 0;
    TraceSecondaryScript();
    if (cursor)
    {
        int argument = 1, typeOffset = 0, valueWord = 6;
        do
        {
            const char *percent = strchr(cursor, '%');
            if (!percent) { TraceSecondaryScript(); break; }
            strcpy(scratch, cursor);
            scratch[percent - cursor] = 0;
            TraceSecondaryScript();
            switch (percent[1])
            {
            case 'f':
                TraceArgument<true>(self, argument, typeOffset, valueWord);
                typeOffset += 8;
                valueWord += 2;
                ++argument;
                break;
            case 'd':
                TraceArgument<false>(self, argument, typeOffset, valueWord);
                typeOffset += 8;
                valueWord += 2;
                ++argument;
                break;
            case '%': TraceSecondaryScript(); break;
            }
            cursor = percent + 2;
        } while (cursor);
    }
    TraceSecondaryScript();
    free(scratch);
}
}

int __stdcall RunSecondaryScript(SecondaryVm *self, float delta)
{
    if (!self->instruction) return -1;
    for (;;)
    {
        if (!(static_cast<double>(self->instruction->time) <= self->time)) break;
        SecondaryInstruction *instruction = self->instruction;
        int opcode = instruction->opcode;
        bool advance = true;
        if (self->difficulty & instruction->difficulty)
        {
            switch (opcode)
            {
            case 0: break;
            case 1: self->instruction = 0; return -1;
            case 10:
                EndSecondaryStackFrame(&self->stack);
                if (!self->stack.top) { self->instruction = 0; return -1; }
                PopRaw(&self->stack, &self->instruction);
                PopRaw(&self->stack, &self->time);
                { int previousTop; PopRaw(&self->stack, &previousTop); self->stack.top = previousTop; }
                if (!self->instruction) return -1;
                break;
            case 15: StartSecondaryThread(self->owner, -1, 0); break;
            case 21: StopSecondaryThreads(self->owner); break;
            case 16:
            {
                const SecondaryValue *payload = reinterpret_cast<const SecondaryValue *>(Payload(instruction));
                const unsigned int index = (payload[0].bits + 4u) >> 2;
                int id = payload[index].integer;
                if (instruction->references & 2) id = ReadSecondaryIntReference(self, id);
                StartSecondaryThread(self->owner, id, 1);
                break;
            }
            case 17:
            {
                int id = ReadSecondaryIntArgument(self, 0);
                SecondaryThread *node = FindSecondaryThread(self->owner, id);
                if (node) node->vm->instruction = 0;
                break;
            }
            case 18:
            {
                int id = ReadSecondaryIntArgument(self, 0);
                SecondaryThread *node = FindSecondaryThread(self->owner, id);
                if (node) node->vm->flags |= 1;
                break;
            }
            case 19:
            {
                int id = ReadSecondaryIntArgument(self, 0);
                SecondaryThread *node = FindSecondaryThread(self->owner, id);
                if (node) node->vm->flags &= ~1u;
                break;
            }
            case 20:
            {
                int id = ReadSecondaryIntArgument(self, 0);
                SecondaryThread *node = FindSecondaryThread(self->owner, id);
                if (node)
                {
                    SecondaryVm *other = node->vm;
                    other->unknown1018 = ReadSecondaryIntArgument(self, 1);
                }
                break;
            }
            case 11:
                if (EnterSecondaryScriptFrame(self, self, 0)) return -1;
                advance = false;
                break;
            case 14:
            {
                int condition; PopInt(&self->stack, &condition);
                if (condition) goto TimedJump;
                break;
            }
            case 13:
            {
                int condition; PopInt(&self->stack, &condition);
                if (condition) break;
            }
            // A taken conditional jump uses the same live instruction as opcode 12.
            case 12:
            TimedJump:
            {
                SecondaryInstruction *cursor = self->instruction;
                const TimedJumpArguments *arguments = reinterpret_cast<const TimedJumpArguments *>(Payload(cursor));
                self->time = static_cast<float>(arguments->time);
                self->instruction = reinterpret_cast<SecondaryInstruction *>(
                    reinterpret_cast<unsigned char *>(cursor) + arguments->displacement);
                advance = false;
                break;
            }
            case 83:
                self->time -= ReadSecondaryIntArgument(self, 0);
                break;
            case 40: BeginSecondaryStackFrame(&self->stack, ReadSecondaryIntArgument(self, 0)); break;
            case 41: EndSecondaryStackFrame(&self->stack); break;
            case 42: PushInt(&self->stack, ReadSecondaryIntArgument(self, 0)); break;
            case 43:
            {
                int *destination = SecondaryIntDestination(self);
                PopValue(&self->stack, 'i', destination);
                break;
            }
            case 44: PushFloat(&self->stack, ReadSecondaryFloatArgument(self, 0)); break;
            case 45:
            {
                float *destination = SecondaryFloatDestination(self, 0);
                PopValue(&self->stack, 'f', destination);
                break;
            }
            case 50: IntegerOperation<50>(&self->stack); break;
            case 52: IntegerOperation<52>(&self->stack); break;
            case 54: IntegerOperation<54>(&self->stack); break;
            case 56: IntegerOperation<56>(&self->stack); break;
            case 58: IntegerOperation<58>(&self->stack); break;
            case 51:
            {
                float right, left;
                PopFloat(&self->stack, &right);
                PopFloat(&self->stack, &left);
                left += right;
                PushSecondaryValue(&self->stack, 'f', &left);
                break;
            }
            case 53:
            {
                float right, left;
                PopFloat(&self->stack, &right);
                PopFloat(&self->stack, &left);
                left -= right;
                PushSecondaryValue(&self->stack, 'f', &left);
                break;
            }
            case 55:
            {
                float right, left;
                PopFloat(&self->stack, &right);
                PopFloat(&self->stack, &left);
                left *= right;
                PushSecondaryValue(&self->stack, 'f', &left);
                break;
            }
            case 57:
            {
                float right, left;
                PopFloat(&self->stack, &right);
                PopFloat(&self->stack, &left);
                left /= right;
                PushSecondaryValue(&self->stack, 'f', &left);
                break;
            }
            case 59: IntegerOperation<59>(&self->stack); break;
            case 61: IntegerOperation<61>(&self->stack); break;
            case 63: IntegerOperation<63>(&self->stack); break;
            case 65: IntegerOperation<65>(&self->stack); break;
            case 67: IntegerOperation<67>(&self->stack); break;
            case 69: IntegerOperation<69>(&self->stack); break;
            case 71:
            {
                int value; PopInt(&self->stack, &value);
                PushInt(&self->stack, value == 0); break;
            }
            case 60: FloatOperation<60>(&self->stack); break;
            case 62: FloatOperation<62>(&self->stack); break;
            case 64: FloatOperation<64>(&self->stack); break;
            case 66: FloatOperation<66>(&self->stack); break;
            case 68: FloatOperation<68>(&self->stack); break;
            case 70: FloatOperation<70>(&self->stack); break;
            case 72:
            {
                float value; PopFloat(&self->stack, &value);
                PushInt(&self->stack, value == 0.0f); break;
            }
            case 73: IntegerOperation<73>(&self->stack); break;
            case 74: IntegerOperation<74>(&self->stack); break;
            case 75: IntegerOperation<75>(&self->stack); break;
            case 76: IntegerOperation<76>(&self->stack); break;
            case 77: IntegerOperation<77>(&self->stack); break;
            case 84:
            {
                SecondaryValue value;
                SecondaryStack *stack = &self->stack;
                if (PopRaw(stack, &value))
                {
                    stack->top -= 4;
                    if (stack->data[stack->top] == 'f')
                    {
                        // Truncate before negating; the resulting stack cell is one word.
                        const int integer = static_cast<int>(value.real);
                        value.integer = static_cast<int>(-static_cast<__int64>(integer));
                        PushSecondaryValue(stack, 'i', &value);
                        break;
                    }
                }
                value.bits = 0u - value.bits;
                PushSecondaryValue(stack, 'i', &value);
                break;
            }
            case 85:
            {
                SecondaryValue value; PopFloat(&self->stack, &value.real);
                value.bits = 0u - value.bits;
                PushSecondaryValue(&self->stack, 'f', &value);
                break;
            }
            case 78:
            {
                int value = ReadSecondaryIntArgument(self, 0);
                // A destination callback must not replace the value being pushed.
                int original = value;
                int *destination = SecondaryIntDestination(self);
                value = Add(value, -1);
                *destination = value;
                PushSecondaryValue(&self->stack, 'i', &original);
                break;
            }
            case 79:
            {
                float value; PopFloat(&self->stack, &value);
                float result = SecondaryScriptSine(value);
                PushFloat(&self->stack, result);
                break;
            }
            case 88:
            {
                float value; PopFloat(&self->stack, &value);
                float result = SecondaryScriptSquareRoot(value);
                PushFloat(&self->stack, result);
                break;
            }
            case 80:
            {
                float value; PopFloat(&self->stack, &value);
                float result = SecondaryScriptCosine(value);
                PushFloat(&self->stack, result);
                break;
            }
            case 81:
            {
                SecondaryScriptPolarPair vector;
                // VC9 i386 fills the outgoing magnitude slot before reading the angle.
                vector.SetPolar(NormalizeAngle(ReadSecondaryFloatArgument(self, 2)),
                                ReadSecondaryFloatArgument(self, 3));
                *SecondaryFloatDestination(self, 0) = vector.x;
                *SecondaryFloatDestination(self, 1) = vector.y;
                break;
            }
            case 86:
            {
                const float argumentX = ReadSecondaryFloatArgument(self, 1);
                const float argumentY = ReadSecondaryFloatArgument(self, 2);
                float *destination = SecondaryFloatDestination(self, 0);
                *destination = SquaredLength(argumentX, argumentY);
                break;
            }
            case 82:
            {
                float result = NormalizeAngle(ReadSecondaryFloatArgument(self, 0));
                *SecondaryFloatDestination(self, 0) = result;
                break;
            }
            case 87:
            {
                double endX = ReadSecondaryFloatArgument(self, 3);
                double endY = ReadSecondaryFloatArgument(self, 4);
                const float result = SecondaryScriptAtan2(
                    static_cast<float>(endY - ReadSecondaryFloatArgument(self, 2)),
                    static_cast<float>(endX - ReadSecondaryFloatArgument(self, 1)));
                *SecondaryFloatDestination(self, 0) = result;
                break;
            }
            case 89:
            {
                // The pinned compiler reads current (1) before target (2).
                const float result = SecondaryScriptAngleDifference(
                    ReadSecondaryFloatArgument(self, 2), ReadSecondaryFloatArgument(self, 1));
                *SecondaryFloatDestination(self, 0) = result;
                break;
            }
            case 30: TraceInstruction(self, instruction); break;
            default:
                if (self->owner->ExecuteInstruction() == -1) return 0;
                break;
            }
        }
        if (advance)
            self->instruction = reinterpret_cast<SecondaryInstruction *>(
                reinterpret_cast<unsigned char *>(self->instruction) + self->instruction->bytes);
    }
    self->time += delta;
    return 0;
}
