#include "m2c_prelude.h"

s32 queue_file_read_path();

void FUN_002afca0(s32 *arg0, void *arg1) {
    *arg0 = queue_file_read_path(M2C_FIELD(arg1, s32 *, 0x20) + *M2C_FIELD(arg1, s32 **, 0x2C), 0, 1);
}
