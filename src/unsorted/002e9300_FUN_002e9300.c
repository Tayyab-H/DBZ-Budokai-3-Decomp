#include "m2c_prelude.h"
#include <stddef.h>

typedef struct GlyphFont GlyphFont;

typedef union {
    u128 alignment;
    struct {
        f32 x, y, depth, scale;
        f32 modulation[4];
        u8 reserved20[0x10];
        u32 flags;
        u8 reserved34[4];
        s8 glyph;
        u8 reserved39[7];
    } draw;
} GlyphEmitConfig;

typedef char GlyphConfigSize[(sizeof(GlyphEmitConfig) == 0x40 && offsetof(GlyphEmitConfig, draw.glyph) == 0x38) ? 1 : -1];

extern u8 *D_0046FDFC;
extern s32 D_005C9F10[];
extern s32 D_005C9F70[];
extern f32 D_005C9F74[], D_005C9F78[];
extern f32 FUN_00253570(s32 glyph);
extern f32 FUN_00253a50(GlyphFont *font, const GlyphEmitConfig *config);
extern void *memset_001258f8(void *, s32, u32);

void FUN_002e9300(void)
{
    GlyphFont *font;
    GlyphEmitConfig config;
    f32 width = 0.0f;
    f32 x;
    s32 i = 0;
    s32 glyph;
    const s32 *row = D_005C9F10;
    u32 flags;

    font = *(GlyphFont **)(D_0046FDFC + 0xEC0);
    while (i < 16 && (glyph = row[4]) != -1) {
        width += FUN_00253570(glyph);
        row++;
        i++;
    }
    x = D_005C9F74[0];
    if (font == 0) {
        return;
    }
    memset_001258f8(&config, 0, sizeof(config));
    flags = (u32)D_005C9F70[0];
    switch (flags & 3u) {
        case 0:
            break;
        case 1:
            x -= width;
            break;
        case 2:
            width *= 0.5f;
            x -= width;
            break;
    }
    config.draw.flags |= flags & 0xcu;
    config.draw.flags |= 0x10000u;
    config.draw.x = x;
    config.draw.y = D_005C9F78[0];
    config.draw.scale = 1.0f;
    config.draw.modulation[0] = 1.0f;
    config.draw.modulation[1] = 1.0f;
    config.draw.modulation[2] = 1.0f;
    config.draw.modulation[3] = 1.0f;
    {
        s32 emitted = 0;
        const s32 *next = D_005C9F10;
        s8 *destination = &config.draw.glyph;
        s32 code;
        while (emitted < 16 && (code = next[4]) != -1) {
            *destination = (s8)code;
            config.draw.x += FUN_00253a50(font, &config);
            next++;
            emitted++;
        }
    }
}
