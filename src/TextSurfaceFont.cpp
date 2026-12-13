#include "TextSurfaceFont.hpp"

TextSurfaceFontView::TextSurfaceFontView()
{
    font = 0;
    weight = 600;
    height = 16;
    width = 0;
    face.assign(g_FontFaceGothic, 13);
}
