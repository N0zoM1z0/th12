#include "SessionScriptPreview.hpp"
#include <new>

// The constructor's real placement and factory inputs. Other owners in the
// primary TU are not accepted from this reduced diagnostic graph.
extern "C" SessionScriptPreviewView *__stdcall SessionScriptPreviewConstructionProbe(
    int operation, SessionScriptPreviewView *owner)
{
    if (operation) return new (owner) SessionScriptPreviewView;
    return CreateSessionScriptPreview();
}
