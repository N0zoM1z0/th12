// Independent frame input for the standard-ABI grace setter; never executed.
void __stdcall SetSecondaryContactGraceTime(int frame);
extern "C" void __stdcall RuntimeStateLeavesProbe(int operation, int frame)
{
    if (operation) SetSecondaryContactGraceTime(frame);
}
