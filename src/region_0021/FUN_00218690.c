#include "m2c_prelude.h"

s32 queue_file_read_by_id();
extern void *D_0046FDD0;

s32 FUN_00218690(void) {
    M2C_FIELD(D_0046FDD0, s32 *, 0x180) = queue_file_read_by_id(0x1E7, 0, 1);
    return M2C_FIELD(D_0046FDD0, s32 *, 0x180);
}
