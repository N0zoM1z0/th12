#include "SecondaryScriptCore.hpp"

// Independent program, manager and input/name. Address-anchor images are never
// run; qualified calls retain the real base implementations for comparison.
extern "C" int __stdcall SecondaryProgramProbe(int kind, SecondaryProgramView *program,
    SecondaryManager *manager, void *data)
{
    switch (kind)
    {
    case 0: return program->SecondaryProgramView::Install(data);
    case 1: return manager->Initialize(program, static_cast<const char *>(data));
    case 2: return manager->Select(program, static_cast<const char *>(data));
    case 3: return program->SecondaryProgramView::ProcessExtension(data);
    case 4: return reinterpret_cast<int>(new SecondaryProgramView);
    case 5: program->~SecondaryProgramView(); break;
    }
    return 0;
}
