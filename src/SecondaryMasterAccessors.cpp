struct SecondaryMasterView;
extern SecondaryMasterView *g_SecondaryMaster;

void __stdcall SetSecondaryHostFlag03C(unsigned int bit)
{
    unsigned int *flags = reinterpret_cast<unsigned int *>(reinterpret_cast<unsigned char *>(g_SecondaryMaster) + 0x3c);
    *flags = (*flags & ~1u) | (bit & 1u);
}
