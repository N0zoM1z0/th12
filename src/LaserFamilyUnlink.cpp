#include "LaserDataConstruction.hpp"

// Native vtable slot 10h of the line and infinite families (4A0664/4A0714).
// Unlike the base entry these overrides leave the list links untouched.
int LaserLineInf::Unlink() { return 0; }
int LaserInfiniteInf::Unlink() { return 0; }
