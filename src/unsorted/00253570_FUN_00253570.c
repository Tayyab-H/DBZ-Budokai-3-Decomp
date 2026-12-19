#include "m2c_prelude.h"

typedef struct {
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
} GlyphBounds;

extern const GlyphBounds D_00452740[27];
extern float __s_abs(float);

f32 FUN_00253570(s32 glyph)
{
    f32 width = 0.0f;

    if (glyph >= 0 && glyph < 27) {
        const GlyphBounds *bounds = &D_00452740[glyph];

        width = __s_abs(bounds->right - bounds->left);
    }
    return width;
}
