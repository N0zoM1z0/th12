#pragma once
#include "SecondaryScriptCore.hpp"

SecondaryManager *__stdcall CreateSecondaryManager(
    SecondaryProgramView *program, const char *subroutineName);
