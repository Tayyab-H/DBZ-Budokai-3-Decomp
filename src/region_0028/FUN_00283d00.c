#include "m2c_prelude.h"
void FUN_002b6140(void);
u8 *allocate_pool_block();
void memset_001258f8();
s32 queue_file_read_by_id(s32, s32, s32);
s32 register_tcb();
void release_pool_block();
typedef union { s128 whole; s32 values[4]; } FileTable;
extern FileTable D_00453480[];
extern M2C_UNK D_0046B7A0[];
extern M2C_UNK D_0046B7B0[];
extern u8 *D_00470820;
typedef struct { u8 pad[10]; u8 flags; u8 rest[29]; } Entry;
extern Entry D_004E0660[];
extern void FUN_00283a00();

void FUN_00283d00(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    FileTable table;
    s32 file;
    if (D_00470820 != 0) release_pool_block(D_00470820);
    D_00470820 = allocate_pool_block(0xF4, 0, D_0046B7A0, 0xC2);
    memset_001258f8(D_00470820, 0, 0xF4);
    *(s32 *)(D_00470820 + 0x4C) = arg0;
    *(s32 *)(D_00470820 + 0x50) = arg1;
    *(s32 *)(D_00470820 + 0x54) = arg3;
    table = *D_00453480;
    file = table.values[3 - ((*(u8 *)((u8 *)D_004E0660 + *(s32 *)(D_00470820 + 0x50) * 40 + 10) >> 4) & 3)];
    FUN_002b6140();
    *(s32 *)(D_00470820 + 0) = queue_file_read_by_id(0x10847, 0, 0);
    *(s32 *)(D_00470820 + 4) = queue_file_read_by_id(0x10848, 0, 0);
    *(s32 *)(D_00470820 + 8) = queue_file_read_by_id(file | 0x10000, 0, 0);
    *(s32 *)(D_00470820 + 12) = queue_file_read_by_id((arg1 + 0x854) | 0x10000, 0, 0);
    if (arg2 != 0) {
        *(s32 *)(D_00470820 + 16) = queue_file_read_by_id(0x10846, 0, 0);
    }
    *(s32 *)(D_00470820 + 0x28) = register_tcb(&FUN_00283a00, 0, arg0, 0x200, 1, D_0046B7B0);
    *(s32 *)(D_00470820 + 0x64) = 2;
    *(s32 *)(D_00470820 + 0x94) = 10;
}
