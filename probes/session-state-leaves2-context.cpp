// Independent selector for the selection follow-up; never executed.
void __cdecl UpdateSessionOwner43c4Selection();
extern "C" void __stdcall SessionStateLeaves2Probe(int operation)
{
    if (operation) UpdateSessionOwner43c4Selection();
}
