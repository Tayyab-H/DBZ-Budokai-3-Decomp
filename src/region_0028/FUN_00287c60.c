#include "m2c_prelude.h"

M2C_UNK FUN_00285c10();
M2C_UNK FUN_002b5ef0();
M2C_UNK destroy_sofdec_playback_slot();
M2C_UNK release_file_request();
M2C_UNK release_pool_block();
M2C_UNK release_transform_record();
M2C_UNK retire_tcb_record();
extern u8 *D_0047082C;

void FUN_00287c60(void)
{
  s32 temp_a0_10;
  s32 temp_a0_11;
  s32 temp_a0_12;
  s32 temp_a0_13;
  s32 temp_a0_8;
  s32 temp_a0_9;
  s32 var_s4;
  u8 *temp_a0;
  u8 *temp_a0_2;
  u8 *temp_a0_3;
  u8 *temp_a0_4;
  u8 *temp_a0_5;
  u8 *temp_a0_6;
  s8 *new_var;
  u8 *temp_a0_7;
  u8 *temp_s0;
  u8 *temp_s1;
  u8 *temp_s2;
  u8 *temp_s3;
  u8 *temp_v0;
  u8 *var_s3;
  temp_s2 = D_0047082C;
  temp_s0 = *((u8 **) (((s8 *) temp_s2) + 0x14));
  if (temp_s0 != ((void *) 0))
  {
    temp_s1 = *((u8 **) (((s8 *) temp_s0) + 0x30));
    FUN_00285c10(temp_s1);
    temp_a0 = *((u8 **) (((s8 *) temp_s1) + 0));
    if (temp_a0 != ((void *) 0))
    {
      release_pool_block(temp_a0);
    }
    new_var = (s8 *) temp_s1;
    temp_a0_2 = *((u8 **) (new_var + 4));
    if (temp_a0_2 != ((void *) 0))
    {
      release_pool_block(temp_a0_2);
    }
    temp_a0_3 = *((u8 **) (new_var + 8));
    if (temp_a0_3 != ((void *) 0))
    {
      release_pool_block(temp_a0_3);
    }
    temp_a0_4 = *((u8 **) (new_var + 0xC));
    if (temp_a0_4 != ((void *) 0))
    {
      release_pool_block(temp_a0_4);
    }
    temp_a0_5 = *((u8 **) (new_var + 0x10));
    if (temp_a0_5 != ((void *) 0))
    {
      release_pool_block(temp_a0_5);
    }
    temp_a0_6 = *((u8 **) (new_var + 0xE0));
    if (temp_a0_6 != ((void *) 0))
    {
      release_pool_block(temp_a0_6);
    }
    temp_a0_7 = *((u8 **) (new_var + 0xE4));
    if (temp_a0_7 != ((void *) 0))
    {
      release_pool_block(temp_a0_7);
    }
    var_s4 = 0;
    var_s3 = temp_s1;
    do
    {
      release_transform_record(*((s32 *) (((s8 *) var_s3) + 0x170)));
      var_s4 += 1;
      var_s3 += 0x30;
    }
    while (var_s4 < 4);
    temp_v0 = *((u8 **) (new_var + 0x230));
    if (temp_v0 != ((void *) 0))
    {
      temp_a0_8 = *((s32 *) (((s8 *) temp_v0) + 0x30));
      temp_s3 = temp_v0 + 0x30;
      if (temp_a0_8 >= 0)
      {
        destroy_sofdec_playback_slot(temp_a0_8);
      }
      *((s32 *) (((s8 *) temp_v0) + 0x30)) = -1;
      *((s16 *) (((s8 *) temp_s3) + 4)) = -1;
      *((s16 *) (((s8 *) temp_s3) + 6)) = -1;
      retire_tcb_record(*((u8 **) (new_var + 0x230)));
    }
    release_pool_block(temp_s1);
    retire_tcb_record(temp_s0);
  }
  temp_a0_9 = *((s32 *) (((s8 *) temp_s2) + 8));
  if (temp_a0_9 != 0)
  {
    release_file_request(temp_a0_9, 0);
  }
  temp_a0_10 = *((s32 *) (((s8 *) temp_s2) + 0xC));
  if (temp_a0_10 != 0)
  {
    release_file_request(temp_a0_10, 0);
  }
  temp_a0_11 = *((s32 *) (((s8 *) temp_s2) + 0x10));
  if (temp_a0_11 != 0)
  {
    release_file_request(temp_a0_11, 0);
  }
  temp_a0_12 = *((s32 *) (((s8 *) temp_s2) + 0));
  if (temp_a0_12 != 0)
  {
    release_file_request(temp_a0_12, 0);
  }
  temp_a0_13 = *((s32 *) (((s8 *) temp_s2) + 4));
  if (temp_a0_13 != 0)
  {
    release_file_request(temp_a0_13, 0);
  }
  release_pool_block(temp_s2);
  D_0047082C = (void *) 0;
  FUN_002b5ef0();
}

