#include "SceneVmIndependentGeometry.hpp"
#include <assert.h>
#include <string.h>

template<class T> struct Guarded
{
    unsigned int before;
    T value;
    unsigned int after;
};

int main()
{
    typedef char SpriteLayout[(offsetof(AnimationDocumentView, sprites) == 0x118 &&
        sizeof(AnimationSpriteView) == 0x48) ? 1 : -1];
    typedef char TweenLayout[(offsetof(SceneVmTweenView<0x20>, duration) == 0x34) ? 1 : -1];
    const unsigned char patterns[] = {0, 0x55, 0xff};
    for (int i = 0; i < 3; ++i)
    {
        Guarded<D3DMATRIX> matrix;
        memset(&matrix, patterns[i], sizeof(matrix));
        Guarded<D3DMATRIX> expected;
        memcpy(&expected, &matrix, sizeof(matrix));
        for (int row = 0; row < 4; ++row)
            for (int column = 0; column < 4; ++column)
                expected.value.m[row][column] = row == column ? 1.0f : 0.0f;
        InitializeSceneVmMatrix(&matrix.value);
        assert(memcmp(&matrix, &expected, sizeof(matrix)) == 0);

        Guarded<SceneVmTweenView<0x20> > tween;
        memset(&tween, patterns[i], sizeof(tween));
        unsigned char snapshot[sizeof(tween)];
        memcpy(snapshot, &tween, sizeof(tween));
        memset(snapshot + offsetof(Guarded<SceneVmTweenView<0x20> >, value) +
            offsetof(SceneVmTweenView<0x20>, duration), 0, sizeof(int));
        ClearSceneVmPairTween(&tween.value);
        assert(memcmp(&tween, snapshot, sizeof(tween)) == 0);
    }

    AnimationDocumentView document;
    AnimationSpriteView sprites[7];
    memset(&document, 0xa5, sizeof(document));
    memset(sprites, 0x5a, sizeof(sprites));
    document.sprites = sprites + 3;
    unsigned char savedDocument[sizeof(document)], savedSprites[sizeof(sprites)];
    memcpy(savedDocument, &document, sizeof(document));
    memcpy(savedSprites, sprites, sizeof(sprites));
    for (int index = -3; index <= 3; ++index)
    {
        assert(GetSceneVmDocumentSprite(&document, index) == sprites + 3 + index);
        assert(memcmp(savedDocument, &document, sizeof(document)) == 0);
        assert(memcmp(savedSprites, sprites, sizeof(sprites)) == 0);
    }
    return 0;
}
