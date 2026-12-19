#include "m2c_prelude.h"

s32 query_render_animation_mask(s32, f32);
M2C_UNK retire_tcb_record(void *);
extern f32 D_004703BC;
extern void *D_00470974;

void FUN_00300760(void *arg0)
{
    void *temp_s1;
    void *temp_a0;
    s32 mask;
    temp_s1 = (u8 *)arg0 + 0x30;
    mask = -1;
    mask &= query_render_animation_mask(*(s32 *)((u8 *)*(void **)((u8 *)*(void **)((u8 *)D_00470974 + 0x30) + 0x1C) + 0x2A4), (f32)**(s32 **)((u8 *)arg0 + 0x48) * D_004703BC);
    if (mask == 0xFF) {
        *(s8 *)((u8 *)*(void **)((u8 *)temp_s1 + 0x18) + 4) = 1;
        *(s32 *)*(void **)((u8 *)temp_s1 + 0x18) = 0;
        retire_tcb_record(arg0);
    }
    temp_a0 = *(void **)((u8 *)temp_s1 + 0x18);
    *(s32 *)temp_a0 = *(s32 *)temp_a0 + 1;
}
