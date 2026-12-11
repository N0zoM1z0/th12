#include "StoredCardCategoryCount.hpp"

// The same external signed category table is used by the score initializer.
extern const char g_StoredCardCategories[113];

int __stdcall CountStoredCardCategory(int category)
{
    int count = 0;
    for (int index = 0; index < 113; ++index)
        if (g_StoredCardCategories[index] == category)
            ++count;
    return count;
}
