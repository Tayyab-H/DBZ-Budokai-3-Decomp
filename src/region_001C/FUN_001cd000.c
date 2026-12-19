#include "m2c_prelude.h"

extern f32 D_004B4210[];
extern f32 D_004B4214[];
extern f32 D_004B4218[];
extern f32 D_004B421C[];

s32 FUN_001cd000(u8 *arg0, u8 *arg1) {
    (*D_004B4210) = M2C_FIELD(M2C_FIELD(arg1, u8 **, 0x2C), f32 *, 0xC);
    (*D_004B4214) = M2C_FIELD(M2C_FIELD(arg1, u8 **, 0x2C), f32 *, 8);
    (*D_004B4218) = M2C_FIELD(M2C_FIELD(arg1, u8 **, 0x2C), f32 *, 4);
    (*D_004B421C) = M2C_FIELD(M2C_FIELD(arg1, u8 **, 0x2C), f32 *, 0);
    return 1;
}
