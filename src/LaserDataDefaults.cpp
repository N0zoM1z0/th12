#include "LaserDataConstruction.hpp"

// These are the actual native base entries, not replacements for the concrete
// family overrides. Opaque argument types do not establish original signatures.
void LaserDataInf::Slot00() {}
int LaserDataInf::Slot04(const void *) { return 0; }
int LaserDataInf::Slot08() { return 0; }
int LaserDataInf::Slot0c() { return 0; }
int LaserDataInf::Unlink()
{
    previous->next = next;
    if (next) next->previous = previous;
    return 0;
}
int LaserDataInf::Transition(int, int) { return 0; }
int LaserDataInf::Slot18(const CameraVector *, const CameraVector *, unsigned int, int) { return 0; }
int LaserDataInf::ApplyArea(const CameraVector *, float, unsigned int, int) { return 0; }
int LaserDataInf::Slot20(unsigned int, unsigned int, unsigned int, unsigned int) { return 0; }
int LaserDataInf::Slot24(const CameraVector *, float) { return 0; }
int LaserDataInf::Slot28() { return 0; }
int LaserDataInf::Slot2c() { return 0; }
int LaserDataInf::Slot30() { return 0; }
int LaserDataInf::Slot34() { return 0; }
int LaserDataInf::Slot38() { return 0; }
int LaserDataInf::Slot3c() { return 0; }
int LaserDataInf::Slot40() { return 0; }
int LaserDataInf::Slot44() { return 0; }
int LaserDataInf::Slot48() { return 0; }
int LaserDataInf::Slot4c() { return 0; }
int LaserDataInf::Slot50() { return 0; }
