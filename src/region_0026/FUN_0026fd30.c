#include "m2c_prelude.h"

M2C_UNK memset_001258f8();
void * register_tcb(void *fn, s32 arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5);
extern void *D_004707F8;
extern u8 D_0046B4A0[];
extern void FUN_0026fc30();

void FUN_0026fd30(void) {
    void *temp_v0;

    M2C_FIELD(D_004707F8, void **, 0x10) = register_tcb(&FUN_0026fc30, 0, 0x3200, 0x200, 0x20, D_0046B4A0);
    temp_v0 = M2C_FIELD(D_004707F8, void **, 0x10);
    memset_001258f8((u8 *)temp_v0 + 0x30, 0, 0x1C);
    M2C_FIELD(temp_v0, s32 *, 0x30) = 0x3C;
}
