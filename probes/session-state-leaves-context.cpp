// Independent selector reaching the standard-ABI session leaves; never run.
void __cdecl PublishSessionScore();
extern "C" void __stdcall SessionStateLeavesProbe(int operation)
{
    if (operation == 1) PublishSessionScore();
}
