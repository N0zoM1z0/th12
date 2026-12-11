#include "StoredCardCategoryCount.hpp"

// The two reviewed title-menu calls convert this count to a page count.
extern "C" int __stdcall StoredCardCategoryCountProbe(int category)
{
    return (CountStoredCardCategory(category) + 9) / 10 + 1;
}
