#include "m2c_prelude.h"
#include "depth_render_record.h"

extern void *allocate_16byte_aligned_block_from_end(u32);
extern void *memcpy_00125740(void *, const void *, u32);
extern const f32 D_00495718, D_00495758;
extern const f32 D_0049571C, D_0049575C;
extern const f32 D_00495720, D_00495760;
extern const f32 D_00495724, D_00495764;
extern const f32 D_00495728, D_00495768;
extern const u8 D_004958A0[];
extern const f32 D_0049572C, D_0049576C;
extern const u8 D_004958B0[];
extern const f32 D_00495730, D_00495770;
extern const u8 D_004958C0[];
extern const f32 D_00495734, D_00495774;
extern const u8 D_004958D0[];

void initialize_depth_render_record_auxiliary_state(DepthRenderRecord *record)
{
    const u32 *header = (const u32 *)record->resource_item_address_0c;
    f32 *callback_data = (f32 *)record->callback_data_260;
    f32 *block;
    s32 mode;
    if (header == 0) return;
    mode = (s32)(*header & 0x03c00000u) >> 22;
    if (mode == 0) return;
    switch (mode) {
    case 6:
        callback_data[0] = D_00495718;
        callback_data[1] = D_00495758;
        break;
    case 7:
        callback_data[0] = D_0049571C;
        callback_data[1] = D_0049575C;
        break;
    case 8:
        callback_data[0] = D_00495720;
        callback_data[1] = D_00495760;
        break;
    case 9:
        callback_data[0] = D_00495724;
        callback_data[1] = D_00495764;
        break;
    case 10:
        block = allocate_16byte_aligned_block_from_end(0x20u);
        memcpy_00125740(block, D_004958A0, 0x10u);
        block[4] = D_00495728;
        block[5] = D_00495768;
        record->callback_data_260[0] = (u32)block;
        break;
    case 11:
        block = allocate_16byte_aligned_block_from_end(0x20u);
        memcpy_00125740(block, D_004958B0, 0x10u);
        block[4] = D_0049572C;
        block[5] = D_0049576C;
        record->callback_data_260[0] = (u32)block;
        break;
    case 12:
        block = allocate_16byte_aligned_block_from_end(0x20u);
        memcpy_00125740(block, D_004958C0, 0x10u);
        block[4] = D_00495730;
        block[5] = D_00495770;
        record->callback_data_260[0] = (u32)block;
        break;
    case 13:
        block = allocate_16byte_aligned_block_from_end(0x20u);
        memcpy_00125740(block, D_004958D0, 0x10u);
        block[4] = D_00495734;
        block[5] = D_00495774;
        record->callback_data_260[0] = (u32)block;
        break;
    }
}
