#include "SecondaryScriptInterpreter.hpp"
#include <assert.h>
#include <limits.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

namespace
{
struct Stream
{
    unsigned int data[512];
    int used;
    Stream() : used(0) { memset(data, 0, sizeof(data)); }
    SecondaryInstruction *Add(int opcode, int words = 0, int references = 0, int time = 0)
    {
        assert(used + 16 + words * 4 <= sizeof(data));
        SecondaryInstruction *result = reinterpret_cast<SecondaryInstruction *>(
            reinterpret_cast<unsigned char *>(data) + used);
        result->time = time; result->opcode = static_cast<short>(opcode);
        result->bytes = static_cast<unsigned short>(16 + words * 4);
        result->arguments = static_cast<unsigned char>(words);
        result->references = static_cast<unsigned short>(references);
        result->difficulty = 0xff;
        used += result->bytes;
        return result;
    }
};
SecondaryValue *Args(SecondaryInstruction *instruction)
{ return reinterpret_cast<SecondaryValue *>(instruction + 1); }
struct Manager : SecondaryManager
{
    int globalInteger, hooks, yield;
    float globalReal;
    Manager() : globalInteger(0), hooks(0), yield(0), globalReal(0.0f)
    {
        memset(&main, 0, sizeof(main)); ResetSecondaryMainThread(this);
        main.difficulty = 0xff; main.stack.frame = 64; program = 0;
    }
    virtual int ExecuteInstruction() { ++hooks; return yield ? -1 : 0; }
    virtual int ReadGlobalInt(int reference) { assert(reference == -2); return globalInteger; }
    virtual int *GlobalIntPointer(int reference) { assert(reference == -2); return &globalInteger; }
    virtual float ReadGlobalFloat(int reference) { assert(reference == -2); return globalReal; }
    virtual float *GlobalFloatPointer(int reference) { assert(reference == -2); return &globalReal; }
};
struct RedirectingExecutionManager : Manager
{
    SecondaryInstruction *replacement;
    explicit RedirectingExecutionManager(SecondaryInstruction *target) : replacement(target) {}
    virtual int ExecuteInstruction()
    {
        ++hooks;
        main.instruction = replacement;
        return 0;
    }
};
struct AliasedDestinationManager : Manager
{
    virtual int *GlobalIntPointer(int reference)
    {
        assert(reference == -2 && main.stack.top == 8);
        return &main.stack.top;
    }
    virtual float *GlobalFloatPointer(int reference)
    {
        assert(reference == -2 && main.stack.top == 8);
        return reinterpret_cast<float *>(main.stack.data);
    }
};
struct MathDestinationManager : Manager
{
    int destinationCalls;
    MathDestinationManager() : destinationCalls(0) {}
    virtual float *GlobalFloatPointer(int reference)
    {
        assert(main.stack.top == 0);
        ++destinationCalls;
        return Manager::GlobalFloatPointer(reference);
    }
};
bool Near(float first, float second)
{ return fabs(static_cast<double>(first) - second) < 0.00001; }
float Bits(unsigned int bits)
{ float value; memcpy(&value, &bits, 4); return value; }
void PushInt(Manager &manager, int value)
{ assert(PushSecondaryValue(&manager.main.stack, 'i', &value) == 0); }
void PushFloat(Manager &manager, float value)
{ assert(PushSecondaryValue(&manager.main.stack, 'f', &value) == 0); }
int PopInt(Manager &manager)
{ int value; assert(PopSecondaryValue(&manager.main.stack, 'i', &value) == 0); return value; }
float PopFloat(Manager &manager)
{ float value; assert(PopSecondaryValue(&manager.main.stack, 'f', &value) == 0); return value; }
void FinishOne(Manager &manager, Stream &stream)
{
    SecondaryInstruction *future = stream.Add(0, 0, 0, 100);
    manager.main.instruction = reinterpret_cast<SecondaryInstruction *>(stream.data);
    assert(RunSecondaryScript(&manager.main, 0.5f) == 0);
    assert(manager.main.instruction == future && manager.main.time == 0.5f);
}
void Arithmetic()
{
    struct IntegerCase { int opcode, left, right, result; };
    const IntegerCase integers[] = {
        {50,7,3,10},{52,7,3,4},{54,-7,3,-21},{56,-7,3,-2},{58,-7,3,-1},
        {59,7,7,1},{61,7,3,1},{63,3,7,1},{65,7,7,1},{67,7,3,1},{69,7,7,1},
        {73,0,7,1},{74,3,0,0},{75,6,3,5},{76,6,3,7},{77,6,3,2}
    };
    for (unsigned int i = 0; i < sizeof(integers)/sizeof(*integers); ++i)
    {
        Manager manager; Stream stream; stream.Add(integers[i].opcode);
        PushInt(manager, integers[i].left); PushInt(manager, integers[i].right);
        FinishOne(manager, stream); assert(PopInt(manager) == integers[i].result);
        assert(manager.main.stack.top == 0);
    }
    struct RealCase { int opcode; float left, right, result; };
    const RealCase reals[] = {{51,1.25f,2.5f,3.75f},{53,5.5f,1.25f,4.25f},
        {55,-2,3,-6},{57,7.5f,2.5f,3}};
    for (unsigned int i = 0; i < sizeof(reals)/sizeof(*reals); ++i)
    {
        Manager manager; Stream stream; stream.Add(reals[i].opcode);
        PushFloat(manager,reals[i].left); PushFloat(manager,reals[i].right);
        FinishOne(manager,stream); assert(PopFloat(manager)==reals[i].result);
    }
    const int comparisons[] = {60,62,64,66,68,70};
    for (int i=0;i<6;++i)
    {
        Manager manager; Stream stream; stream.Add(comparisons[i]);
        PushFloat(manager,Bits(0x7fc00001)); PushFloat(manager,1.0f);
        FinishOne(manager,stream); assert(PopInt(manager)==(comparisons[i]==62));
    }
    { Manager m; Stream s; s.Add(50); PushInt(m,7); PushFloat(m,3.75f);
      FinishOne(m,s); assert(PopInt(m)==10); }
    { Manager m; Stream s; s.Add(71); PushInt(m,0); FinishOne(m,s); assert(PopInt(m)==1); }
    { Manager m; Stream s; s.Add(72); PushFloat(m,0.0f); FinishOne(m,s); assert(PopInt(m)==1); }
    for (int trial = 0; trial != 4; ++trial)
    {
        Manager manager; Stream stream; stream.Add(84);
        PushInt(manager, 37);
        if (trial == 0) PushFloat(manager, 3.75f);
        else if (trial == 1) PushFloat(manager, -2147483648.0f);
        else if (trial == 2) PushInt(manager, INT_MIN);
        else PushInt(manager, -7);
        FinishOne(manager, stream);
        assert(manager.main.stack.top == 16 && manager.main.stack.data[8] == 'i');
        const int expected[] = {-3, INT_MIN, INT_MIN, 7};
        assert(PopInt(manager) == expected[trial] && PopInt(manager) == 37);
        assert(manager.main.stack.top == 0);
    }
    // Native opcode85 negates the stored word, rather than numeric float sign.
    { Manager m; Stream s; s.Add(85); PushFloat(m,1.0f); FinishOne(m,s); assert(PopFloat(m)==-4.0f); }
}
void InPlaceIntegerResults()
{
    const int opcodes[] = {54, 56, 58};
    for (int op = 0; op < 3; ++op)
        for (int mask = 0; mask < 4; ++mask)
            for (int sign = 0; sign < 2; ++sign)
            {
                Manager manager; Stream stream; stream.Add(opcodes[op]);
                const int left = sign ? 7 : -7;
                PushInt(manager, 0x12345678);
                if (mask & 1) PushFloat(manager, sign ? 7.75f : -7.75f);
                else PushInt(manager, left);
                if (mask & 2) PushFloat(manager, 3.75f);
                else PushInt(manager, 3);
                FinishOne(manager, stream);
                assert(manager.main.stack.top == 16 && manager.main.stack.data[8] == 'i');
                const int expected = op == 0 ? left * 3 : op == 1 ? left / 3 : left % 3;
                assert(PopInt(manager) == expected);
                assert(PopInt(manager) == 0x12345678 && !manager.main.stack.top);
            }
    // Multiplication wraps the converted integer word without widening the stack cell.
    Manager manager; Stream stream; stream.Add(54);
    PushInt(manager, 0x12345678);
    PushFloat(manager, -2147483648.0f); PushInt(manager, 3);
    FinishOne(manager, stream);
    assert(PopInt(manager) == INT_MIN);
    assert(PopInt(manager) == 0x12345678 && !manager.main.stack.top);
}
void InPlaceFloatResults()
{
    // The two native arithmetic arms overwrite the rounded left operand
    // and push its float word. Preserve both mixed tags and the lower cell.
    const int opcodes[] = {53, 57};
    for (int op = 0; op < 2; ++op)
        for (int mask = 0; mask < 4; ++mask)
        {
            Manager manager; Stream stream; stream.Add(opcodes[op]);
            PushInt(manager, 0x12345678);
            if (mask & 1) PushInt(manager, -16777217);
            else PushFloat(manager, -16777216.0f);
            if (mask & 2) PushInt(manager, 2);
            else PushFloat(manager, 2.0f);
            FinishOne(manager, stream);
            assert(manager.main.stack.top == 16);
            assert(manager.main.stack.data[8] == 'f');
            assert(PopFloat(manager) == (op == 0 ? -16777218.0f : -8388608.0f));
            assert(PopInt(manager) == 0x12345678 && !manager.main.stack.top);
        }
    {
        Manager manager; Stream stream; stream.Add(57);
        PushFloat(manager, Bits(0x80000000u)); PushInt(manager, 2);
        FinishOne(manager, stream);
        float result = PopFloat(manager);
        unsigned int word;
        memcpy(&word, &result, sizeof(word));
        assert(word == 0x80000000u);
    }
}
void ConsecutiveInPlaceFloatResults()
{
    Manager manager; Stream stream;
    stream.Add(53);
    Args(stream.Add(42,1))[0].integer=5;
    stream.Add(57);
    Args(stream.Add(44,1))[0].real=1.5f;
    stream.Add(53);
    Args(stream.Add(42,1))[0].integer=2;
    stream.Add(57);
    PushInt(manager,0x12345678);
    PushFloat(manager,24.0f);
    PushInt(manager,4);
    FinishOne(manager,stream);
    assert(manager.main.stack.top==16 && manager.main.stack.data[8]=='f');
    assert(PopFloat(manager)==1.25f);
    assert(PopInt(manager)==0x12345678 && !manager.main.stack.top);
}

struct TraceReadManager : Manager
{
    int reads;
    TraceReadManager() : reads(0) {}
    virtual int ReadGlobalInt(int reference)
    {
        assert(reference==-2 && reads==0 && main.stack.top==24);
        ++reads; return 7;
    }
    virtual float ReadGlobalFloat(int reference)
    {
        assert(reference==-2 && reads==1 && main.stack.top==16);
        ++reads; return 3.25f;
    }
};

void TraceTypedArgumentOffsets()
{
    TraceReadManager manager; Stream stream;
    SecondaryInstruction *trace=stream.Add(30,13,30);
    trace->arguments=5;
    unsigned char *p=reinterpret_cast<unsigned char *>(trace+1);
    *reinterpret_cast<int *>(p)=16;
    strcpy(reinterpret_cast<char *>(p+4),"%f/%d/%%/%d/%f");
    p[20]='i'; *reinterpret_cast<int *>(p+24)=-2;
    p[28]='g'; *reinterpret_cast<float *>(p+32)=-1.0f;
    p[36]='f'; *reinterpret_cast<float *>(p+40)=-2.0f;
    p[44]='i'; *reinterpret_cast<int *>(p+48)=-1;
    PushInt(manager,0x34567812);
    PushInt(manager,19);
    PushFloat(manager,2.75f);
    FinishOne(manager,stream);
    assert(manager.reads==2 && manager.main.stack.top==8);
    assert(PopInt(manager)==0x34567812 && !manager.main.stack.top);
}
struct TraceMutationManager : Manager
{
    SecondaryInstruction *trace;
    int reads;
    TraceMutationManager() : trace(0), reads(0) {}
    virtual int ReadGlobalInt(int reference)
    {
        assert(reference == -2 && reads == 0 && main.stack.top == 16);
        ++reads;
        // The next trace argument samples the updated reference mask and tag.
        trace->references |= 4;
        reinterpret_cast<unsigned char *>(trace + 1)[20] = 'g';
        return 11;
    }
};
void TraceLiveArguments()
{
    TraceMutationManager manager; Stream stream;
    manager.trace = stream.Add(30, 7, 2);
    manager.trace->arguments = 3;
    unsigned char *payload = reinterpret_cast<unsigned char *>(manager.trace + 1);
    *reinterpret_cast<int *>(payload) = 8;
    strcpy(reinterpret_cast<char *>(payload + 4), "%d/%f");
    payload[12] = 'i'; *reinterpret_cast<int *>(payload + 16) = -2;
    payload[20] = 'i'; *reinterpret_cast<float *>(payload + 24) = -1.0f;
    PushInt(manager, 0x13572468);
    PushFloat(manager, 3.5f);
    FinishOne(manager, stream);
    assert(manager.reads == 1 && manager.main.stack.top == 8);
    assert(PopInt(manager) == 0x13572468 && !manager.main.stack.top);
}
struct TraceReplacementManager : Manager
{
    SecondaryInstruction *replacement;
    int reads;
    TraceReplacementManager() : replacement(0), reads(0) {}
    virtual int ReadGlobalInt(int reference)
    {
        assert(reference == -2 && reads == 0 && main.stack.top == 16);
        ++reads;
        // Preserve the original format scan, but replace the live argument source.
        main.instruction = replacement;
        return 17;
    }
};
void TraceReplacementArguments()
{
    for (int length = 12; length <= 24; ++length)
    {
        TraceReplacementManager manager;
        Stream original, replacement;
        SecondaryInstruction *trace = original.Add(30, 7, 2);
        trace->arguments = 3;
        unsigned char *payload = reinterpret_cast<unsigned char *>(trace + 1);
        *reinterpret_cast<int *>(payload) = 8;
        strcpy(reinterpret_cast<char *>(payload + 4), "%d/%f");
        payload[12] = 'i'; *reinterpret_cast<int *>(payload + 16) = -2;
        payload[20] = 'i'; *reinterpret_cast<int *>(payload + 24) = 123;
        manager.replacement = replacement.Add(30, (length + 23) / 4, 4);
        manager.replacement->arguments = 3;
        unsigned char *live = reinterpret_cast<unsigned char *>(manager.replacement + 1);
        *reinterpret_cast<int *>(live) = length;
        live[length + 12] = 'g';
        // The tag keeps the byte offset; the value uses the truncated word offset.
        // Exercise every remainder, not only the aligned format lengths.
        *reinterpret_cast<float *>(live + (length / 4) * 4 + 16) = -1.0f;
        SecondaryInstruction *future = replacement.Add(0, 0, 0, 100);
        PushInt(manager, 0x13572468);
        PushFloat(manager, 3.5f);
        manager.main.instruction = trace;
        assert(RunSecondaryScript(&manager.main, 0.5f) == 0);
        assert(manager.main.instruction == future && manager.main.time == 0.5f);
        assert(manager.reads == 1 && manager.main.stack.top == 8);
        assert(PopInt(manager) == 0x13572468 && !manager.main.stack.top);
    }
}
struct PostDecrementManager : Manager
{
    int destinationCalls;
    PostDecrementManager() : destinationCalls(0) {}
    virtual int *GlobalIntPointer(int reference)
    {
        assert(reference == -2 && main.stack.top == 8);
        ++destinationCalls;
        globalInteger = 123;
        return &globalInteger;
    }
};
void PostDecrementOriginalValue()
{
    const int values[] = {0, -3, INT_MIN, INT_MAX};
    for (unsigned int i = 0; i < sizeof(values) / sizeof(values[0]); ++i)
    {
        PostDecrementManager manager; Stream stream;
        manager.globalInteger = values[i];
        Args(stream.Add(78, 1, 1))[0].integer = -2;
        PushInt(manager, 0x13572468);
        FinishOne(manager, stream);
        assert(manager.destinationCalls == 1);
        assert(manager.globalInteger == static_cast<int>(static_cast<unsigned int>(values[i]) - 1u));
        assert(manager.main.stack.top == 16 && manager.main.stack.data[8] == 'i');
        assert(PopInt(manager) == values[i]);
        assert(PopInt(manager) == 0x13572468 && !manager.main.stack.top);
    }
}
void ValuesAndMath()
{
    { Manager m; Stream s; Args(s.Add(42,1))[0].integer=17; FinishOne(m,s); assert(PopInt(m)==17); }
    { Manager m; Stream s; Args(s.Add(44,1))[0].real=2.25f; FinishOne(m,s); assert(PopFloat(m)==2.25f); }
    { Manager m; Stream s; Args(s.Add(43,1,1))[0].integer=0; PushFloat(m,7.75f);
      FinishOne(m,s); assert(*reinterpret_cast<int *>(m.main.stack.data+64)==7); }
    { Manager m; Stream s; Args(s.Add(45,1,1))[0].real=0.0f; PushInt(m,7);
      FinishOne(m,s); assert(*reinterpret_cast<float *>(m.main.stack.data+64)==7.0f); }
    { Manager m; Stream s; m.globalInteger=9; Args(s.Add(78,1,1))[0].integer=-2;
      FinishOne(m,s); assert(PopInt(m)==9 && m.globalInteger==8); }
    { Manager m; Stream s; s.Add(79); PushFloat(m,0.5f); FinishOne(m,s); assert(Near(PopFloat(m),0.47942555f)); }
    { Manager m; Stream s; s.Add(80); PushFloat(m,0.0f); FinishOne(m,s); assert(PopFloat(m)==1.0f); }
    { Manager m; Stream s; s.Add(88); PushFloat(m,9.0f); FinishOne(m,s); assert(PopFloat(m)==3.0f); }
    { Manager m; Stream s; SecondaryValue *a=Args(s.Add(81,4,3));
      a[0].real=0; a[1].real=4; a[2].real=0; a[3].real=2;
      FinishOne(m,s); assert(*reinterpret_cast<float *>(m.main.stack.data+64)==2.0f);
      assert(*reinterpret_cast<float *>(m.main.stack.data+68)==0.0f); }
    { Manager m; Stream s; SecondaryValue *a=Args(s.Add(81,4,15));
      a[0].real=0; a[1].real=4; a[2].real=-1; a[3].real=-1;
      PushFloat(m,0.0f); PushFloat(m,2.5f);
      FinishOne(m,s); assert(*reinterpret_cast<float *>(m.main.stack.data+64)==2.5f);
      assert(*reinterpret_cast<float *>(m.main.stack.data+68)==0.0f && m.main.stack.top==0); }
    { Manager m; Stream s; m.globalReal=7.0f; Args(s.Add(82,1,1))[0].real=-2.0f;
      FinishOne(m,s); assert(Near(m.globalReal,0.7168145f)); }
    { Manager m; Stream s; SecondaryValue *a=Args(s.Add(86,3,1));
      a[0].real=0; a[1].real=3; a[2].real=4;
      FinishOne(m,s); assert(*reinterpret_cast<float *>(m.main.stack.data+64)==25.0f); }
    { MathDestinationManager m; Stream s; SecondaryValue *a=Args(s.Add(86,3,7));
      a[0].real=-2; a[1].real=a[2].real=-1;
      // X is popped first, then Y; both reads precede destination resolution.
      // Squaring 4097 in single precision first would lose the low bit.
      PushFloat(m,1.0f); PushInt(m,4097);
      FinishOne(m,s); assert(m.globalReal==16785410.0f && m.destinationCalls==1);
      assert(m.main.stack.top==0); }
    { MathDestinationManager m; Stream s; SecondaryValue *a=Args(s.Add(86,3,7));
      a[0].real=-2; a[1].real=-2; a[2].real=-1;
      m.globalReal=3.0f; PushFloat(m,-4.0f);
      FinishOne(m,s); assert(m.globalReal==25.0f && m.destinationCalls==1); }
    { Manager m; Stream s; SecondaryValue *a=Args(s.Add(86,3,1));
      a[0].real=0; a[1].real=-0.0f; a[2].real=0.0f;
      FinishOne(m,s); assert(*reinterpret_cast<unsigned int *>(m.main.stack.data+64)==0u); }
    { Manager m; Stream s; SecondaryValue *a=Args(s.Add(87,5,1));
      a[0].real=0; a[1].real=1; a[2].real=2; a[3].real=4; a[4].real=6;
      FinishOne(m,s); assert(Near(*reinterpret_cast<float *>(m.main.stack.data+64),0.9272952f)); }
    { MathDestinationManager m; Stream s; SecondaryValue *a=Args(s.Add(87,5,31));
      a[0].real=-2; a[1].real=a[2].real=a[3].real=a[4].real=-1;
      PushFloat(m,2.0f); PushFloat(m,1.0f); PushFloat(m,6.0f); PushFloat(m,4.0f);
      FinishOne(m,s); assert(Near(m.globalReal,0.9272952f) && m.destinationCalls==1); }
    { Manager m; Stream s; SecondaryValue *a=Args(s.Add(89,3,1));
      a[0].real=0; a[1].real=0; a[2].real=4;
      FinishOne(m,s); assert(Near(*reinterpret_cast<float *>(m.main.stack.data+64),-2.2831855f)); }
    { MathDestinationManager m; Stream s; SecondaryValue *a=Args(s.Add(89,3,7));
      a[0].real=-2; a[1].real=-1; a[2].real=-1;
      PushFloat(m,2.0f); PushFloat(m,0.25f);
      FinishOne(m,s); assert(Near(m.globalReal,1.75f) && m.destinationCalls==1);
      assert(m.main.stack.top==0); }
}
void AliasedAssignments()
{
    {
        AliasedDestinationManager m; Stream s;
        Args(s.Add(43, 1, 1))[0].integer = -2;
        PushInt(m, 20);
        m.main.stack.data[16] = 'f';
        // The destination write changes top before the tag is popped.
        FinishOne(m, s);
        assert(m.main.stack.top == 0 && m.main.stack.data[0] == 'i');
    }
    for (int convert = 0; convert < 2; ++convert)
    {
        AliasedDestinationManager m; Stream s;
        Args(s.Add(45, 1, 1))[0].real = -2.0f;
        // The low byte becomes the tag before conversion. The upper bytes
        // would form a signaling NaN if read through an x87 float load.
        unsigned int word = convert ? 0x7fa12369u : 0x7fa12366u;
        assert(PushSecondaryValue(&m.main.stack, convert ? 'f' : 'i', &word) == 0);
        FinishOne(m, s);
        assert(m.main.stack.top == 0);
        SecondaryValue actual;
        memcpy(&actual.bits, m.main.stack.data, sizeof(actual.bits));
        // Compare stored bits: VC9 may keep a cast-to-float operand wide
        // inside a comparison instead of rounding it to binary32.
        const unsigned int expected = convert ? 0x4eff4247u : word;
        assert(actual.bits == expected);
    }
}
void Control()
{
    {
        Manager m; Stream s;
        SecondaryInstruction *hook = s.Add(999);
        m.main.instruction = hook;
        m.main.time = Bits(0x7fc01234u);
        assert(RunSecondaryScript(&m.main, 0.5f) == 0);
        assert(m.main.instruction == hook && m.hooks == 0 && m.main.time != m.main.time);
    }
    {
        Stream s;
        SecondaryInstruction *hook = s.Add(999);
        s.Add(1); // The pre-callback cursor must not determine the advance.
        SecondaryInstruction *replacement = s.Add(1);
        SecondaryInstruction *future = s.Add(0, 0, 0, 100);
        RedirectingExecutionManager m(replacement);
        m.main.instruction = hook;
        assert(RunSecondaryScript(&m.main, 0.5f) == 0);
        assert(m.main.instruction == future && m.hooks == 1 && m.main.time == 0.5f);
    }
    for (int opcode=12; opcode<=14; ++opcode)
    {
        Manager m; Stream s;
        SecondaryInstruction *jump = s.Add(opcode, 2);
        s.Add(1); // A taken jump bypasses the ordinary advance.
        SecondaryInstruction *target = s.Add(999, 0, 0, 3);
        SecondaryInstruction *future = s.Add(0, 0, 0, 100);
        Args(jump)[0].integer = reinterpret_cast<unsigned char *>(target) -
            reinterpret_cast<unsigned char *>(jump);
        Args(jump)[1].integer = 3;
        m.main.instruction = jump;
        if (opcode != 12) PushFloat(m, opcode == 14 ? 1.75f : 0.75f);
        assert(RunSecondaryScript(&m.main, 0.5f) == 0);
        assert(m.main.instruction == future && m.hooks == 1 && m.main.time == 3.5f);
        assert(m.main.stack.top == 0);
    }
    for (int opcode=12;opcode<=14;++opcode)
    {
        Manager m; Stream s; SecondaryInstruction *jump=s.Add(opcode,2);
        Args(jump)[0].integer=24; Args(jump)[1].integer=3;
        SecondaryInstruction *future=s.Add(0,0,0,100);
        m.main.instruction=jump;
        if (opcode!=12) PushInt(m,opcode==14);
        assert(RunSecondaryScript(&m.main,0.5f)==0 && m.main.instruction==future && m.main.time==3.5f);
    }
    for (int opcode=13; opcode<=14; ++opcode)
        for (int taken=0; taken<2; ++taken)
        {
            Manager m; Stream s;
            SecondaryInstruction *jump=s.Add(opcode,2);
            s.Add(999);
            SecondaryInstruction *future=s.Add(0,0,0,100);
            Args(jump)[0].integer=reinterpret_cast<unsigned char *>(future) -
                reinterpret_cast<unsigned char *>(jump);
            Args(jump)[1].integer=3;
            m.main.instruction=jump;
            const bool nonzero = (opcode==14) == (taken!=0);
            PushFloat(m,nonzero ? 1.75f : 0.75f);
            assert(RunSecondaryScript(&m.main,0.5f)==0 && m.main.instruction==future);
            assert(m.hooks==(taken ? 0 : 1) && m.main.time==(taken ? 3.5f : 0.5f));
            assert(m.main.stack.top==0);
        }
    // A relative branch can point backwards within the same instruction stream.
    // The new signed time is applied before the target's time gate is tested.
    const int targetTimes[] = {-5, 3, 16777217};
    const float expectedTimes[] = {-4.5f, 3.5f, 16777216.0f};
    for (int opcode=12; opcode<=14; ++opcode)
        for (unsigned int j=0; j<sizeof(targetTimes)/sizeof(*targetTimes); ++j)
        {
            Manager m; Stream s;
            SecondaryInstruction *target=s.Add(999,0,0,INT_MAX);
            s.Add(999);
            SecondaryInstruction *jump=s.Add(opcode,2);
            SecondaryInstruction *next=s.Add(0,0,0,INT_MAX);
            Args(jump)[0].integer=reinterpret_cast<unsigned char *>(target) -
                reinterpret_cast<unsigned char *>(jump);
            Args(jump)[1].integer=targetTimes[j];
            assert(Args(jump)[0].integer<0);
            m.main.instruction=jump;
            PushInt(m,0x12345678);
            if (opcode!=12) PushFloat(m,opcode==14 ? 1.75f : 0.75f);
            assert(RunSecondaryScript(&m.main,0.5f)==0);
            assert(m.main.instruction==target && m.main.instruction!=next);
            assert(m.main.time==expectedTimes[j] && m.hooks==0);
            assert(m.main.stack.top==8 && PopInt(m)==0x12345678 && !m.main.stack.top);
        }
    { Manager m; Stream s; Args(s.Add(83,1))[0].integer=2; s.Add(0,0,0,100);
      m.main.instruction=reinterpret_cast<SecondaryInstruction *>(s.data);
      assert(RunSecondaryScript(&m.main,0.5f)==0 && m.main.time==-1.5f); }
    { Manager m; Stream s; SecondaryInstruction *stop=s.Add(1,0,0,2); m.main.instruction=stop;
      for(int i=0;i<4;++i) assert(RunSecondaryScript(&m.main,0.5f)==0);
      assert(m.main.time==2.0f && RunSecondaryScript(&m.main,0.5f)==-1 && !m.main.instruction); }
    { Manager m; Stream s; SecondaryInstruction *stop=s.Add(1); stop->difficulty=0;
      FinishOne(m,s); assert(m.hooks==0); }
    { Manager m; Stream s; SecondaryInstruction *hook=s.Add(999); m.main.instruction=hook; m.yield=1;
      assert(RunSecondaryScript(&m.main,0.5f)==0 && m.main.instruction==hook && m.main.time==0 && m.hooks==1); }
    { Manager m; Stream s; s.Add(999); FinishOne(m,s); assert(m.hooks==1); }
    { Manager m; m.main.instruction=0; assert(RunSecondaryScript(&m.main,0.5f)==-1 && m.main.time==0); }
    { Manager m; Stream s; s.Add(30,9); SecondaryInstruction *trace=reinterpret_cast<SecondaryInstruction *>(s.data);
      trace->arguments=3; unsigned char *p=reinterpret_cast<unsigned char *>(trace+1);
      *reinterpret_cast<int *>(p)=16; strcpy(reinterpret_cast<char *>(p+4),"%f/%d/%%");
      p[20]='g'; p[21]='f'; *reinterpret_cast<float *>(p+24)=2.5f;
      p[28]='i'; p[29]='i'; *reinterpret_cast<int *>(p+32)=7;
      FinishOne(m,s); assert(m.main.stack.top==0); }
}
struct Program : SecondaryProgramView
{
    virtual int Install(void *) { abort(); return -1; }
    virtual int ProcessExtension(void *) { abort(); return -1; }
};
void CallsAndThreads()
{
    Stream child,worker; child.used=worker.used=16;
    Args(child.Add(40,1))[0].integer=4;
    Args(child.Add(42,1,1))[0].integer=0;
    Args(child.Add(43,1,1))[0].integer=-2;
    child.Add(10);
    Args(worker.Add(40,1))[0].integer=0; worker.Add(10);
    Program program;
    program.subroutineCount=2;
    program.subroutines=static_cast<SecondarySubroutine *>(malloc(2*sizeof(SecondarySubroutine)));
    program.subroutines[0].name="child"; program.subroutines[0].body=reinterpret_cast<unsigned char *>(child.data);
    program.subroutines[1].name="worker"; program.subroutines[1].body=reinterpret_cast<unsigned char *>(worker.data);
    for (int nearCapacity = 0; nearCapacity < 2; ++nearCapacity)
    {
        Manager m; m.program = &program;
        Stream parent;
        SecondaryInstruction *call = parent.Add(11, 5);
        unsigned char *payload = reinterpret_cast<unsigned char *>(call + 1);
        *reinterpret_cast<int *>(payload) = 16;
        strcpy(reinterpret_cast<char *>(payload + 4), "child");
        call->arguments = 1;
        m.main.instruction = call;
        const unsigned int timeWord = 0x7fa12369u;
        memcpy(&m.main.time, &timeWord, sizeof(timeWord));
        int top = nearCapacity ? 4088 : 4;
        const unsigned int savedFrame = 64, untouched = 0x12345678u;
        memcpy(m.main.stack.data + top - 4, &savedFrame, sizeof(savedFrame));
        memcpy(m.main.stack.data + 4092, &untouched, sizeof(untouched));
        m.main.stack.top = top;
        assert(EnterSecondaryScriptFrame(&m.main, &m.main, 0) == 0);
        assert(m.main.instruction == reinterpret_cast<SecondaryInstruction *>(child.data + 4));
        assert(m.current == &m.main && m.main.time == 0);
        const unsigned int *words = reinterpret_cast<const unsigned int *>(m.main.stack.data + top - 4);
        assert(words[0] == savedFrame && words[1] == static_cast<unsigned int>(top));
        if (nearCapacity)
            assert(m.main.stack.top == 4092 && words[2] == untouched);
        else
            assert(m.main.stack.top == 16 && words[2] == timeWord &&
                words[3] == reinterpret_cast<unsigned int>(call));
    }
    {
        Manager m; m.program=&program; m.main.stack.frame=0; Stream parent;
        Args(parent.Add(40,1))[0].integer=0;
        SecondaryInstruction *call=parent.Add(11,7); call->arguments=2;
        unsigned char *p=reinterpret_cast<unsigned char *>(call+1);
        *reinterpret_cast<int *>(p)=16; strcpy(reinterpret_cast<char *>(p+4),"child");
        p[20]=p[21]='i'; *reinterpret_cast<int *>(p+24)=7;
        Args(parent.Add(42,1))[0].integer=99;
        FinishOne(m,parent);
        assert(m.globalInteger==7 && m.main.stack.frame==0 && m.main.stack.top==12);
        assert(PopInt(m)==99 && m.main.stack.top==4 && m.current==&m.main);
    }
    {
        Manager m; m.program=&program; Stream parent;
        SecondaryInstruction *spawn=parent.Add(15,5); spawn->arguments=1;
        unsigned char *p=reinterpret_cast<unsigned char *>(spawn+1);
        *reinterpret_cast<int *>(p)=16; strcpy(reinterpret_cast<char *>(p+4),"worker");
        parent.Add(0,0,0,100); m.main.instruction=reinterpret_cast<SecondaryInstruction *>(parent.data);
        assert(UpdateSecondaryScripts(&m,0.5f)==0 && m.threads.next);
        assert(m.threads.next->vm->time==0 && m.threads.next->vm->stack.top==16);
        assert(UpdateSecondaryScripts(&m,0.5f)==0 && !m.threads.next && m.current==&m.main);
    }
    for (int length = 12; length < 16; ++length)
    {
        for (int resolve = 0; resolve < 2; ++resolve)
        {
            Manager m; m.program = &program; m.globalInteger = 57;
            Stream parent;
            SecondaryInstruction *spawn = parent.Add(16, 6, resolve ? 2 : 0);
            spawn->arguments = 2;
            SecondaryValue *payload = Args(spawn);
            payload[0].integer = length;
            strcpy(reinterpret_cast<char *>(payload + 1), "worker");
            // The ID stays in word 4 even for a nonaligned length.
            payload[4].integer = resolve ? -2 : 55;
            payload[5].integer = 91;
            FinishOne(m, parent);
            assert(m.threads.next && m.threads.next->vm->id == (resolve ? 57 : 55));
            ReleaseSecondaryAuxiliaryThreads(&m);
        }
    }
    {
        Manager m; m.program=&program; Stream parent;
        SecondaryInstruction *spawn=parent.Add(16,5); spawn->arguments=2;
        unsigned char *p=reinterpret_cast<unsigned char *>(spawn+1);
        *reinterpret_cast<int *>(p)=12; strcpy(reinterpret_cast<char *>(p+4),"worker");
        *reinterpret_cast<int *>(p+16)=55;
        FinishOne(m,parent); assert(m.threads.next->vm->id==55);
        SecondaryVm *other=m.threads.next->vm; other->flags=0x80;
        Stream controls; Args(controls.Add(18,1))[0].integer=55;
        Args(controls.Add(19,1))[0].integer=55;
        SecondaryValue *set=Args(controls.Add(20,2)); set[0].integer=55; set[1].integer=9;
        Args(controls.Add(17,1))[0].integer=55; controls.Add(21);
        m.main.time=0; FinishOne(m,controls);
        assert(other->flags==0x80 && other->unknown1018==9 && other->instruction==0);
        ReleaseSecondaryAuxiliaryThreads(&m); ResetSecondaryMainThread(&m);
    }
}
}
int main()
{
    Arithmetic(); InPlaceIntegerResults(); InPlaceFloatResults(); ConsecutiveInPlaceFloatResults(); TraceTypedArgumentOffsets(); TraceLiveArguments(); TraceReplacementArguments(); PostDecrementOriginalValue(); ValuesAndMath(); AliasedAssignments(); Control(); CallsAndThreads();
    return 0;
}
