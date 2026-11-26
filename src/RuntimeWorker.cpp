#include "RuntimeWorker.hpp"

void RuntimeWorkerView::Stop()
{
    if (thread)
    {
        stopRequested = 1;
        active = 0;
        while (WaitForSingleObject(thread, 200) == WAIT_TIMEOUT)
        {
            stopRequested = 1;
            active = 0;
            Sleep(1);
        }
        CloseHandle(thread);
        thread = 0;
        entry = 0;
    }
}
