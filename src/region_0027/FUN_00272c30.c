#include "m2c_prelude.h"

u8 *allocate_pool_block();
M2C_UNK memset_001258f8();
s32 queue_file_read_by_id();
extern M2C_UNK D_0046B4F0[];
extern u8 *D_004707FC;
extern M2C_UNK D_00470800;
extern u8 D_0058F680[];

void FUN_00272c30(s32 arg0)
{
    u8 **temp_s1;
    temp_s1 = (u8 **)((u8 *)&D_00470800 + arg0 * 4);
    if (*temp_s1 == 0) {
        *temp_s1 = allocate_pool_block(0x7C0, 0, D_0046B4F0, 0xAB);
        D_004707FC = *temp_s1;
        memset_001258f8(D_004707FC, 0, 0x7C0);
        *(s32 *)(D_004707FC + 0x44) = arg0;
        *(s32 *)(D_004707FC + 0) = queue_file_read_by_id(0x107F1, 0, 1);
        *(s32 *)(D_004707FC + 4) = queue_file_read_by_id((arg0 + 0x7F2) | 0x10000, 0, 1);
        *(s32 *)(D_004707FC + 8) = queue_file_read_by_id(0x10A9C, 0, 1);
        *(u8 **)(D_004707FC + 0x54) = D_0058F680 + arg0 * 0xD680 + 0xD41D;
    }
}
