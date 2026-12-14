#include "AnimationTextureLifetime.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

namespace
{
struct GuardedTexture
{
    unsigned int before;
    AnimationDocumentTextureView row;
    unsigned int after;
};
struct TextureObject
{
    void **methods;
};
void *methods[3];
TextureObject object;
GuardedTexture *active;
unsigned char *replacement;
unsigned int releases;
bool replaceSource;

ULONG WINAPI Release(IDirect3DTexture9 *self)
{
    assert(self == reinterpret_cast<IDirect3DTexture9 *>(&object));
    assert(active->row.texture == self);
    ++releases;
    if (replaceSource)
    {
        free(active->row.source);
        active->row.source = replacement;
        replacement = 0;
    }
    return 7;
}

void Example(bool texture, bool source, bool replace)
{
    GuardedTexture actual, expected;
    memset(&actual, 0xa5, sizeof(actual));
    actual.row.texture = texture ? reinterpret_cast<IDirect3DTexture9 *>(&object) : 0;
    actual.row.source = source ? static_cast<unsigned char *>(malloc(23)) : 0;
    if (source)
    {
        assert(actual.row.source);
        memset(actual.row.source, 0x63, 23);
    }
    replacement = replace ? static_cast<unsigned char *>(malloc(37)) : 0;
    if (replace) assert(replacement);
    active = &actual;
    releases = 0;
    replaceSource = replace;
    memcpy(&expected, &actual, sizeof(actual));
    expected.row.texture = 0;
    expected.row.source = 0;
    ReleaseAnimationDocumentTexture(&actual.row);
    assert(!memcmp(&actual, &expected, sizeof(actual)));
    assert(releases == (texture ? 1u : 0u));
    assert(!replacement);
    ReleaseAnimationDocumentTexture(&actual.row);
    assert(!memcmp(&actual, &expected, sizeof(actual)));
    assert(releases == (texture ? 1u : 0u));
}
}

int main()
{
    methods[2] = reinterpret_cast<void *>(Release);
    object.methods = methods;
    Example(false, false, false);
    Example(false, true, false);
    Example(true, false, false);
    Example(true, true, false);
    Example(true, false, true);
    Example(true, true, true);
    return 0;
}
