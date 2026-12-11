#include "HintTextParsing.hpp"

// Independent genuine text, list, and byte-count inputs; diagnostic only.
extern "C" int __stdcall HintTextParsingProbe(int operation, const HintKeyword *entries,
    int count, char *text, char *key, char *value, unsigned int *remaining)
{
    switch (operation)
    {
    case 0: return LookupHintKeyword(text, entries, count);
    case 1: return reinterpret_cast<int>(TrimHintText(text));
    case 2: return reinterpret_cast<int>(SplitHintLine(text, key, value));
    default: return reinterpret_cast<int>(ReadHintLine(text, remaining, key));
    }
}
