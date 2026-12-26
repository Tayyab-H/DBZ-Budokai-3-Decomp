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
typedef struct EntryBank EntryBank;
typedef struct {
    u8 *scene;
    s32 context;
    s16 index;
    s16 secondary;
} EntryResult;

extern s32 FUN_00253690(const EntryBank *, s32, EntryResult *);
extern void *memset_001258f8(void *, int, u32);
extern f32 FUN_00253320(u8 *, u8 *, f32, f32);

f32 FUN_00253fc0(const EntryBank *ctx, u8 *record)
{
    s32 lookup_result;
    EntryResult entry;
    GlyphDraw packet;
    f32 width;
    f32 height;
    const u8 *scene;
    const s32 *offsets;
    const u8 *frame;
    long first;
    u32 index_or_flags;

    lookup_result = FUN_00253690(ctx, *(s16 *)(record + 0x34), &entry);
    if (lookup_result == 0)
        return *(f32 *)record;

    scene = entry.scene;
    index_or_flags = (u32)(s32)entry.index;
    first = *(const s32 *)(scene + 0x18);
    offsets = (const s32 *)(*(const s32 *)(scene + 0x14) + (u32)scene);
    frame = scene + *(const s32 *)((const u8 *)offsets + (((s32)index_or_flags - (s32)first) * 4));
    width = (f32)*(const s16 *)(frame + 0x10);
    height = (f32)*(const s16 *)(frame + 0x12);

    memset_001258f8(&packet, 0, sizeof(packet));
    {
        f32 *target = packet.origin;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(record)
            sqc2 vf1, 0(target)
        }
    }
    packet.inset.top = 0.5f;
    packet.inset.right = width - 0.5f;
    packet.inset.bottom = height - 0.5f;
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
    index_or_flags = *(u32 *)(record + 0x30);
    packet.flags = ((index_or_flags & 0x30000) >> 15) | 1;
    packet.text_resource = (u32)entry.scene;
    packet.render_resource = (u32)entry.context;
    packet.count = entry.index;
    packet.mode = 0;
    return FUN_00253320((u8 *)&packet, record, width, height);
}
