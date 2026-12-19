#include "m2c_prelude.h"

u8 * allocate_pool_block();
M2C_UNK memset_001258f8();
s32 queue_file_read_by_id();
extern s32 *D_00452680[];
extern s32 *D_00452684[];
extern M2C_UNK D_0046AE28[];

u8 *FUN_00254260(s32 arg0)
{
  s32 *temp_s0;
  s32 *temp_s3;
  s32 temp_v1;
  s32 temp_v1_2;
  u8 *temp_v0;
  u8 *temp_v0_2;
  u8 *temp_v0_3;
  temp_v0 = allocate_pool_block(0x14, 0, &(*D_0046AE28), 0xCC);
  memset_001258f8(temp_v0, 0, 0x14);
  temp_v0_2 = allocate_pool_block(0x18, 0, &(*D_0046AE28), 0x3F8);
  memset_001258f8(temp_v0_2, 0, 0x18);
  temp_s0 = D_00452680[0];
  temp_v1 = *temp_s0;
  if (temp_v1 != (-1))
  {
    *((s32 *) (((s8 *) temp_v0_2) + 0x10)) = queue_file_read_by_id(temp_v1 | 0x10000, 0, 1);
  }
  *((s32 **) (((s8 *) temp_v0_2) + 0)) = temp_s0;
  *((u8 **) (((s8 *) temp_v0) + 0xC)) = temp_v0_2;
  temp_v0_3 = allocate_pool_block(0x18, 0, &(*D_0046AE28), 0x3F8);
  memset_001258f8(temp_v0_3, 0, 0x18);
  temp_s3 = D_00452684[arg0];
  temp_v1_2 = *temp_s3;
  if (temp_v1_2 != (-1))
  {
    *((s32 *) (((s8 *) temp_v0_3) + 0x10)) = queue_file_read_by_id(temp_v1_2 | 0x10000, 0, 1);
  }
  *((s32 **) (((s8 *) temp_v0_3) + 0)) = temp_s3;
  *((u8 **) (((s8 *) temp_v0) + 8)) = temp_v0_3;
  *((s32 *) (((s8 *) temp_v0) + 4)) = 0x10840000;
  *((s32 *) (((s8 *) temp_v0) + 0)) = (s32) ((arg0 << 8) + 0x10840100);
  return temp_v0;
}

