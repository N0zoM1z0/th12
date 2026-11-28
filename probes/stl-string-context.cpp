// Independent string operations reaching the game's instantiation; never run.
#include <string>
extern "C" int __stdcall StlStringProbe(std::string *text, const char *value, int operation)
{
    if (operation) text->assign(value);
    else text->erase(0, 1);
    return static_cast<int>(text->size());
}
