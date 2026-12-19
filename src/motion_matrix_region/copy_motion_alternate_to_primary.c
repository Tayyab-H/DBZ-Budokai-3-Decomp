#include "m2c_prelude.h"

M2C_UNK copy_64_byte_blocks_thunk();

void copy_motion_alternate_to_primary(void *arg0) {
    copy_64_byte_blocks_thunk(M2C_FIELD(arg0, s32 *, 0x45C), M2C_FIELD(arg0, s32 *, 0x460), (u32) (M2C_FIELD(arg0, s32 *, 0x418) << 7) >> 6);
}
