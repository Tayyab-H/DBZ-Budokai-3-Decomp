#include "m2c_prelude.h"

s32 queue_file_read_path();
extern void FUN_002b04f0();

s32 FUN_002b0590(void *arg0, void *arg1) {
    M2C_FIELD(arg1, s32 *, 0) = (s32) M2C_FIELD(M2C_FIELD(arg1, void **, 0x2C), s32 *, 4);
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    M2C_FIELD(arg0, s32 *, 0x1C) = queue_file_read_path(M2C_FIELD(arg1, s32 *, 0x20) + M2C_FIELD(M2C_FIELD(arg1, void **, 0x2C), s32 *, 0), 0, 1);
    M2C_FIELD(arg0, void **, 0x10) = (void *) &FUN_002b04f0;
    return 3;
}
