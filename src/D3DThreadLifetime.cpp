#include "RuntimeWorker.hpp"

// Native RTTI: D3DThreadInf derives directly from ThreadInf (the observed
// RuntimeWorkerView). Its implicit destructor only runs the base Stop.
struct D3DThreadInf : RuntimeWorkerView
{
};

D3DThreadInf *__cdecl CreateD3DThread()
{
    return new D3DThreadInf;
}
