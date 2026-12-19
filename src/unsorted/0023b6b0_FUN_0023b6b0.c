#include "m2c_prelude.h"
#include "render_record_queue.h"

typedef struct SceneMaskTable {
    u32 mask[6];
} SceneMaskTable;

extern const SceneMaskTable D_004500E0;
extern u8 *D_0046FDFC;
extern u8 D_0058BF70[];
extern s32 FUN_0021c2a0(u32);
extern s32 FUN_0021c3d0(s32);
extern u8 *FUN_0021c400(s32);

void FUN_0023b6b0(s32 side)
{
    SceneMaskTable masks;
    u8 *context = D_0046FDFC;
    u8 *actor = FUN_0021c400(FUN_0021c3d0(side));
    masks = D_004500E0;

    if (FUN_0021c2a0(0x80000000u)) {
        s16 render_mode = *(s16 *)(context + 0xE52);
        if (render_mode == 0 || render_mode == 1) {
            u8 *row = D_0058BF70 + (u32)side * 0x70u + 0x3A0;
            s32 index;
            u8 *cursor;
            const u32 *mask;
            set_render_dispatch_mode(0);
            index = 0;
            cursor = row;
            do {
                collect_and_render_records_for_node(*(RenderRecordNode **)(cursor + 0x30));
                ++index;
                cursor += 4;
            } while (index < 8);

            index = 0;
            mask = masks.mask;
            do {
                if (*(u16 *)(actor + 0x4C) & *mask)
                    render_record_if_active(*(void **)(row + 0x50));
                ++index;
                ++mask;
                row += 4;
            } while (index < 6);
        }
    }
}
