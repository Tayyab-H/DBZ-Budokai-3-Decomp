#include "m2c_prelude.h"

M2C_UNK copy_64_byte_blocks_thunk();

void copy_motion_primary_to_alternate(void *arg0) {
    copy_64_byte_blocks_thunk(M2C_FIELD(arg0, s32 *, 0x460), M2C_FIELD(arg0, s32 *, 0x45C), (u32) (M2C_FIELD(arg0, s32 *, 0x418) << 7) >> 6);
}
