#include "AnimationVmArguments.hpp"
#include "AnimationRandom.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <string.h>

MainRuntimeView g_MainRuntime = {0};
RandomStateView g_PrimaryRandomState = {0x1234, 0, 0};
RandomStateView g_TextRandomState = {0x5678, 0, 0};

int main()
{
    AnimationVmArgumentView vm;
    memset(&vm, 0, sizeof(vm));
    vm.integers[0] = 16777217;
    vm.integers[1] = -19;
    vm.extraIntegers[0] = 31;
    vm.extraIntegers[1] = -37;
    vm.reals[0] = 12.75f;
    vm.reals[1] = -19.75f;
    assert(ReadAnimationIntArgument(&vm, 10000) == 16777217);
    assert(ReadAnimationFloatArgument(&vm, 10000.0f) == 16777217.0);
    volatile float narrowed = static_cast<float>(ReadAnimationFloatArgument(&vm, 10000.0f));
    assert(narrowed == 16777216.0f);
    assert(ReadAnimationFloatArgument(&vm, 10001.0f) == -19.0f);
    assert(ReadAnimationIntArgument(&vm, 10004) == 12);
    assert(ReadAnimationIntArgument(&vm, 10005) == -19);
    assert(ReadAnimationIntArgument(&vm, 10008) == 31);
    assert(ReadAnimationFloatArgument(&vm, 10009.0f) == -37.0f);

    float operand = 10004.75f;
    assert(ReadAnimationFloatArgument(&vm, operand) == 12.75f);
    *AnimationFloatDestination(&vm, &operand) = 17.25f;
    assert(vm.reals[0] == 17.25f && operand == 10004.75f);
    // A float selector is not an integer destination; fallback writes the operand.
    int integerOperand = 10004;
    assert(AnimationIntDestination(&vm, &integerOperand) == &integerOperand);
    *AnimationIntDestination(&vm, &integerOperand) = 91;
    assert(integerOperand == 91 && vm.reals[0] == 17.25f);
    assert(ReadAnimationIntArgument(&vm, integerOperand) == 91);

    operand = 10023.0f;
    *AnimationFloatDestination(&vm, &operand) = 2.0f;
    assert(vm.rotation.x == 2.0f);
    assert(ReadAnimationFloatArgument(&vm, operand) == 2.0f);
    assert(ReadAnimationIntArgument(&vm, 10023) == 10023);
    operand = 10015.0f;
    *AnimationFloatDestination(&vm, &operand) = 13.0f;
    assert(vm.position.z == 13.0f && ReadAnimationFloatArgument(&vm, operand) == 13.0f);
    integerOperand = 10009;
    *AnimationIntDestination(&vm, &integerOperand) = 41;
    assert(vm.extraIntegers[1] == 41 && integerOperand == 10009);

    // IDs inside selector guards may still be literal/fallback arms.
    operand = 10008.0f;
    assert(AnimationFloatDestination(&vm, &operand) == &operand);
    operand = 10016.0f;
    assert(AnimationFloatDestination(&vm, &operand) == &operand);
    operand = -12.25f;
    assert(AnimationFloatDestination(&vm, &operand) == &operand);
    assert(ReadAnimationFloatArgument(&vm, operand) == -12.25f);
    assert(ReadAnimationIntArgument(&vm, 10010) == 10010);
    assert(ReadAnimationIntArgument(&vm, 10021) == 10021);

    AnimationVmGlobalArgumentView &globals =
        *reinterpret_cast<AnimationVmGlobalArgumentView *>(&g_MainRuntime);
    globals.vector434.x = 3.0f; globals.vector434.y = 5.0f; globals.vector434.z = 7.0f;
    globals.vector458.x = 11.0f; globals.vector458.y = 13.0f; globals.vector458.z = 17.0f;
    assert(ReadAnimationFloatArgument(&vm, 10016.0f) == 3.0f);
    assert(ReadAnimationFloatArgument(&vm, 10018.0f) == 7.0f);
    assert(ReadAnimationFloatArgument(&vm, 10019.0f) == 11.0f);
    assert(ReadAnimationFloatArgument(&vm, 10021.0f) == 17.0f);

    for (int primary = 0; primary < 2; ++primary)
    {
        vm.flags2 = primary ? 0x81 : 0x80;
        RandomStateView &selected = primary ? g_PrimaryRandomState : g_TextRandomState;
        RandomStateView &other = primary ? g_TextRandomState : g_PrimaryRandomState;
        RandomStateView expected = selected, untouched = other;
        float expectedUnit = AnimationRandomUnit(&expected);
        assert(ReadAnimationFloatArgument(&vm, 10011.0f) == expectedUnit);
        float expectedSigned = AnimationRandomSignedUnit(&expected);
        assert(ReadAnimationFloatArgument(&vm, 10012.0f) == expectedSigned);
        float expectedAngle = AnimationRandomSignedRange(&expected, 3.1415927410125732f);
        assert(ReadAnimationFloatArgument(&vm, 10010.0f) == expectedAngle);
        double expectedWord = static_cast<double>(RandomNext32(&expected));
        assert(ReadAnimationFloatArgument(&vm, 10022.0f) == expectedWord);
        int expectedInteger = static_cast<int>(RandomNext32(&expected));
        assert(ReadAnimationIntArgument(&vm, 10022) == expectedInteger);
        assert(selected.seed == expected.seed && selected.calls == expected.calls);
        assert(other.seed == untouched.seed && other.calls == untouched.calls);
    }
    // Literal/fallback arms and destinations consume neither random state.
    unsigned int primaryCalls = g_PrimaryRandomState.calls, textCalls = g_TextRandomState.calls;
    operand = 10022.0f;
    assert(AnimationFloatDestination(&vm, &operand) == &operand);
    integerOperand = 10022;
    assert(AnimationIntDestination(&vm, &integerOperand) == &integerOperand);
    assert(ReadAnimationFloatArgument(&vm, 10026.0f) == 10026.0f);
    assert(ReadAnimationIntArgument(&vm, 10011) == 10011);
    assert(primaryCalls == g_PrimaryRandomState.calls && textCalls == g_TextRandomState.calls);
    return 0;
}
