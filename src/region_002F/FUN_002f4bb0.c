#include "m2c_prelude.h"
void sample_render_track_c_from_segment_chain(s32, f32 *, s32, f32);
extern u8 *D_00470970;

struct RenderRecordNode;

typedef struct TrackSlots {
    struct RenderRecordNode *node;
    u8 *slots[36];
    u8 pad94;
    s8 options[9];
    s16 offsets[7];
    u8 padAC[0x10];
    f32 timer;
    s16 phase;
    u16 ids[36];
} TrackSlots;


void FUN_002f4bb0(TrackSlots *arg0, s16 arg1)
{
    f32 sp40[8];
    u8 *temp_s2;
    u16 temp_t1;
    u32 temp_s1;
    u32 temp_s0;
    temp_t1 = arg0->ids[arg1];
    if (temp_t1 != 0xFFFF) {
        temp_s2 = arg0->slots[arg1];
        temp_s1 = (u16)(temp_t1 % 10);
        temp_s0 = (u16)(temp_t1 / 10);
        sample_render_track_c_from_segment_chain(
            *(s32 *)(*(u8 **)(*(u8 **)(D_00470970 + 0x8) + 0x1C) + (s16)(arg1 + 4) * 4),
            sp40, -1, 0.0f);
        *(f32 *)(temp_s2 + 0x20) = sp40[0];
        *(f32 *)(temp_s2 + 0x24) = sp40[1];
        *(f32 *)(temp_s2 + 0x34) = -20.0f;
        *(f32 *)(temp_s2 + 0x3C) = 20.0f;
        *(f32 *)(temp_s2 + 0x30) = -20.0f;
        *(f32 *)(temp_s2 + 0x38) = 20.0f;
        *(f32 *)(temp_s2 + 0x44) = 40.0f * temp_s0;
        *(f32 *)(temp_s2 + 0x40) = 40.0f * temp_s1;
        *(f32 *)(temp_s2 + 0x48) = 40.0f * ((u16)temp_s1 + 1);
        *(f32 *)(temp_s2 + 0x4C) = 40.0f * ((u16)temp_s0 + 1);
    }
}
