#include "m2c_prelude.h"

M2C_UNK begin_fade_increment_with_callbacks();
void set_fade_step(f32 step);
extern M2C_UNK D_002A4F00[];
extern f32 D_004703BC;
extern u8 *D_004708D0;
extern void FUN_002a4f10();

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x0, 0x10, 0x14, 0x18, 0x1c, 0x20, 0x24, 0x28, 0x2c, 0x30, 0x34], gap at: 0x8. */
s32 FUN_002a4f70(u8 *arg0, u8 *arg1) {
    f32 temp_f20;
    u8 *temp_s1;

    temp_s1 = D_004708D0;
    temp_f20 = *M2C_FIELD(arg1, f32 **, 0x2C);
    begin_fade_increment_with_callbacks(0xA, &(*D_002A4F00), 0);
    M2C_FIELD(temp_s1, s32 *, 0x144) = 0;
    set_fade_step((100.0f * (0.01f * D_004703BC)) / temp_f20);
    M2C_FIELD(arg0, M2C_UNK **, 0x10) = &FUN_002a4f10;
    return 3;
}
