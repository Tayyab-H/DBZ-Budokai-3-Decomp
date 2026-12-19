#include "m2c_prelude.h"

M2C_UNK memset_001258f8();
void * register_tcb(void *entry, s32 arg1, s32 stack, s32 size, s32 arg4, void *arg5);
extern void *D_00470808;
extern void FUN_00276840();
extern u8 D_0046B530[];

void FUN_00276a40(void) {
    void *temp_v0;

    M2C_FIELD(D_00470808, void **, 0x20) = register_tcb(&FUN_00276840, 0, 0x3000, 0x200, 4, &D_0046B530);
    temp_v0 = M2C_FIELD(D_00470808, void **, 0x20);
    memset_001258f8((u8 *)temp_v0 + 0x30, 0, 0x1C);
    M2C_FIELD(temp_v0, s32 *, 0x30) = 0x3C;
}
