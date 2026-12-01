// Include the genuine bomb-spend caller and independent variable inputs.
// This diagnostic address-anchor image is never executed.
void __stdcall UpdateSessionHostLives(void *, int, int);
void __stdcall UpdateSessionHostBombs(void *, int, int);
void __cdecl SpendSessionBomb();
extern "C" void __stdcall SessionHostCountersProbe(void *host, int active, int fragments, int operation)
{
    if (!operation) SpendSessionBomb();
    else if (operation == 1) UpdateSessionHostLives(host, active, fragments);
    else UpdateSessionHostBombs(host, active, fragments);
}
