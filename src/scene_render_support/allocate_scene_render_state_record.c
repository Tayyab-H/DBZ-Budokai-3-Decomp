#include "m2c_prelude.h"

u8 * allocate_16byte_aligned_block();
M2C_UNK memset_001258f8();

u8 *allocate_scene_render_state_record(u8 *arg0) {
    u8 *temp_v0;

    if (arg0 == NULL) {
        return NULL;
    }
    temp_v0 = allocate_16byte_aligned_block(0x100);
    memset_001258f8(temp_v0, 0, 0x100);
    /* VU0 macro code */
    asm {
        sqc2 vf28, 0(temp_v0)
        sqc2 vf29, 0x10(temp_v0)
        sqc2 vf30, 0x20(temp_v0)
        sqc2 vf31, 0x30(temp_v0)
    }
    if (temp_v0 != NULL) {
        M2C_FIELD(temp_v0, s32 *, 0xE0) = 0;
        M2C_FIELD(temp_v0, s32 *, 0xE4) = 0;
        M2C_FIELD(temp_v0, s32 *, 0xE8) = 0;
        M2C_FIELD(temp_v0, s32 *, 0xEC) = 0x3E800000;
    }
    M2C_FIELD(temp_v0, s32 *, 0xF0) = (s32) M2C_FIELD(arg0, s32 *, 0x4C);
    M2C_FIELD(temp_v0, s32 *, 0xF4) = (s32) M2C_FIELD(arg0, s32 *, 0x58);
    return temp_v0;
}
