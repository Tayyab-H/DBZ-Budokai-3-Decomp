#include "m2c_prelude.h"

typedef struct { f32 left, top, right, bottom; } GlyphRect;
typedef struct {
    f32 timing;
    u32 flags;
    u8 pad08[8];
    u32 text_resource;
    u32 render_resource;
    s16 count;
    s16 mode;
    u8 pad1c[4];
    f32 origin[4];
    u8 pad30[0x10];
    GlyphRect inset;
    f32 direction[4];
} GlyphDraw;
typedef struct {
    u8 pad00[4];
    u32 render_resource;
    u8 pad08[4];
    const u32 *text_resource;
} GlyphContext;

extern const GlyphRect D_00452900[4];
extern u8 D_004E066A[];
extern void *memset_001258f8(void *, int, u32);
extern void *memcpy_00125740(void *, const void *, u32);
extern f32 FUN_00253320(u8 *, u8 *, f32, f32);
extern float __s_abs(float);

void FUN_002538e0(const GlyphContext *ctx, u8 *record)
{
    s16 glyph = *(s16 *)(record + 0x34);
    s8 shape = (s8)(D_004E066A[glyph * 0x28] & 3);
    const GlyphRect *bounds = &D_00452900[shape];
    GlyphDraw packet;
    u32 flags;

    memset_001258f8(&packet, 0, sizeof(packet));
    {
        f32 *target = packet.origin;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(record)
            sqc2 vf1, 0(target)
        }
    }
    memcpy_00125740(&packet.inset, bounds, sizeof(packet.inset));
    packet.inset.left += 0.5f;
    packet.inset.top += 0.5f;
    packet.inset.right -= 0.5f;
    packet.inset.bottom -= 0.5f;
    {
        f32 *target = packet.direction;
        const u8 *source = record + 0x10;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(target)
        }
    }
    packet.timing = 0.0f;
    flags = *(u32 *)(record + 0x30);
    packet.flags = ((flags & 0x30000) >> 15) | 1;
    packet.text_resource = ctx->text_resource[1];
    packet.render_resource = ctx->render_resource;
    packet.count = 1;
    packet.mode = 0;
    FUN_00253320((u8 *)&packet, record, __s_abs(bounds->right - bounds->left), __s_abs(bounds->bottom - bounds->top));
}
