#include "m2c_prelude.h"

M2C_UNK FUN_0028df20();
M2C_UNK FUN_0028dfc0();
M2C_UNK FUN_002b6140();
u8 * FUN_002c0630();
M2C_UNK FUN_002e3f80();
M2C_UNK * allocate_pool_block();
M2C_UNK memset_001258f8();
s32 queue_file_read_by_id();
M2C_UNK release_pool_block();
extern M2C_UNK D_0046B440[];
extern M2C_UNK *D_004707E0;
extern M2C_UNK D_0058F5D0[];

void FUN_0026e4a0(void)
{
  if (D_004707E0 != ((u8 *) 0))
  {
    release_pool_block(D_004707E0);
  }
  D_004707E0 = allocate_pool_block(0x280, 0, &(*D_0046B440), 0xDE);
  memset_001258f8(D_004707E0, 0, 0x280);
  memset_001258f8(&(*D_0058F5D0), 0, 0x84);
  FUN_002b6140();
  *((u8 **) (((s8 *) D_004707E0) + 0x20)) = FUN_002c0630(0x1084E, 0x3110, 0);
  *((s16 *) (((s8 *) (*((u8 **) (((s8 *) D_004707E0) + 0x20)))) + 0x3A)) = 3;
  FUN_002e3f80(0x3100, 0);
  *((s32 *) (((s8 *) D_004707E0) + 0)) = queue_file_read_by_id(0x107F4, 0, 0);
  *((s32 *) (((s8 *) D_004707E0) + 4)) = queue_file_read_by_id(0x107F6, 0, 0);
  *((s32 *) (((s8 *) D_004707E0) + 8)) = queue_file_read_by_id(0x107F5, 0, 0);
  *((s32 *) (((s8 *) D_004707E0) + 0x60)) = 0;
  *((s32 *) (((s8 *) D_004707E0) + 0x90)) = 2;
  *((s32 *) (((s8 *) D_004707E0) + 0xC0)) = 8;
  *((s32 *) (((s8 *) D_004707E0) + 0xF0)) = 0x2F;
  *((s32 *) (((s8 *) D_004707E0) + 0x120)) = 0xA;
  *((s32 *) (((s8 *) D_004707E0) + 0x150)) = 0xC;
  *((s32 *) (((s8 *) D_004707E0) + 0x180)) = 0x61;
  *((s32 *) (((s8 *) D_004707E0) + 0x1B0)) = 0xD;
  *((s32 *) (((s8 *) D_004707E0) + 0x1E0)) = 0x12;
  *((s32 *) (((s8 *) D_004707E0) + 0x240)) = 0;
  FUN_0028df20();
  FUN_0028dfc0(6, 0, 0, 0, 0, 0, 0, 0, 0x1F);
}





