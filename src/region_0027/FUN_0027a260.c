#include "m2c_prelude.h"

void memset_001258f8();
void * register_tcb();
extern void *D_0047080C;
extern u8 D_0046B540[];
extern void FUN_00279fd0();

void FUN_0027a260(void) {
    void *temp_v0;

    M2C_FIELD(D_0047080C, void **, 0x20) = register_tcb(&FUN_00279fd0, 0, 0x3000, 0x200, 0x10, &D_0046B540);
    temp_v0 = M2C_FIELD(D_0047080C, void **, 0x20);
    memset_001258f8((u8 *)temp_v0 + 0x30, 0, 0x1C);
    M2C_FIELD(temp_v0, s32 *, 0x30) = 0x3C;
}
