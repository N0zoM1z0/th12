#include "RuntimeWindowStartup.hpp"
#include "ErrorLog.hpp"
#include "WholeFile.hpp"
#include <string.h>

void __cdecl SaveRuntimeLog()
{
    if (g_RuntimeLog.buffer.end != g_RuntimeLog.buffer.text)
    {
        AppendLog(&g_RuntimeLog.buffer, "---------------------------------------------------------- \r\n");
        if (g_RuntimeLog.hasError)
            MessageBoxA(0, g_RuntimeLog.buffer.text, "log", MB_ICONERROR);
        WriteWholeFile("./log.txt", g_RuntimeLog.buffer.text, static_cast<unsigned int>(strlen(g_RuntimeLog.buffer.text)));
    }
}
