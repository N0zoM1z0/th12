#include "AnimationDocument.hpp"

// The reviewed load-trace callee at TH12 004622E0 immediately returns.
// Keep its real variadic declaration and ordinary empty C++ body so LTCG can
// see its register effects. This support body has no separate exact credit.
void __cdecl TraceAnimationLoad(...) {}
