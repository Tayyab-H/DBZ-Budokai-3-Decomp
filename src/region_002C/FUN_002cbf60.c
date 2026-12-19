#include "m2c_prelude.h"

M2C_UNK record_character_animation_status_event();
extern void (*D_004564C0[])(void);
extern void *D_00470570;
extern void *D_0047091C;

void FUN_002cbf60(void) {
    s32 temp_v0;
    void *temp_s0;

    temp_s0 = D_0047091C;
    if (M2C_FIELD(D_00470570, s32 *, 0x88EC) == 0) {
        temp_v0 = M2C_FIELD(temp_s0, s32 *, 8);
        if (temp_v0 >= 0) {
            D_004564C0[temp_v0]();
        }
        M2C_FIELD(temp_s0, f32 *, 0x1C) = (f32) M2C_FIELD(temp_s0, f32 *, 0x18);
        M2C_FIELD(temp_s0, f32 *, 0x18) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x18) + M2C_FIELD(D_00470570, f32 *, 0x88F0));
        record_character_animation_status_event(0, 0);
    }
}
