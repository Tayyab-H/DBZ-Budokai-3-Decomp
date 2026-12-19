#include "m2c_prelude.h"

M2C_UNK memset_001258f8();
void * register_tcb(void *fn, s32 arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5);
extern void *D_00470974;
extern u8 D_0046F9A0[];
extern void FUN_00304cf0();

void FUN_00304f50(void)
{
    void *temp_v0;

    M2C_FIELD(D_00470974, void **, 0x3C) = register_tcb(&FUN_00304cf0, 0, 0x3000, 0x200, 0x2000, D_0046F9A0);
    temp_v0 = M2C_FIELD(D_00470974, void **, 0x3C);
    memset_001258f8((u8 *)temp_v0 + 0x30, 0, 0xC);
}
