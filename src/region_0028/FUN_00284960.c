#include "m2c_prelude.h"
void *allocate_pool_block(s32, s32, void *, s32);
M2C_UNK memset_001258f8();
s32 queue_file_read_by_id(s32, s32, s32);
s32 register_tcb();
extern s32 D_0046B7B8[];
extern s32 D_0046B7C8[];
extern s32 D_0046B828[];
extern u8 D_0046B818[];
extern void *D_00470824;
extern s32 D_00470828;
extern void FUN_00283f30();
void FUN_00284960(s32 arg0, s32 arg1, s32 arg2, s32 unused)
{
    if (D_00470828++ <= 0) {
        D_00470824 = allocate_pool_block(0xAC, 0, D_0046B818, 0x70);
        memset_001258f8(D_00470824, 0, 0xAC);
        *(s32 *)((s8 *)D_00470824 + 0x20) = queue_file_read_by_id(0x10AC0, 0, 0);
        *(s32 *)((s8 *)D_00470824 + 0x24) = queue_file_read_by_id(0x10AC1, 0, 0);
        *(s32 *)((s8 *)D_00470824 + 0) = arg2;
        *(s32 *)((s8 *)D_00470824 + 8) = arg1;
        *(s32 *)((s8 *)D_00470824 + 0x48) = D_0046B7B8[arg1];
        *(s32 *)((s8 *)D_00470824 + 0x78) = D_0046B7C8[arg1];
        *(s32 *)((s8 *)D_00470824 + 0x38) = register_tcb(&FUN_00283f30, 0, arg0, 0x200, 0x100000, D_0046B828);
        memset_001258f8(*(s32 *)((s8 *)D_00470824 + 0x38) + 0x30, 0, 0x10);
        *(s32 *)((s8 *)D_00470824 + 0x44) = 3;
    }
}
