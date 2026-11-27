#include "Archive.hpp"
#include "AnimationDocument.hpp"

// The canonical trace entries are complete RET-only owners. These hooks do not
// emit output or read their caller-supplied arguments.
void __cdecl ArchiveTrace(const char *,...) {}
void __cdecl TraceAnimationLoad(...) {}
void __cdecl TraceAnimationTexture(const char *,...) {}
