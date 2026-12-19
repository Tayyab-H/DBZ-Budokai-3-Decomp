#include "m2c_prelude.h"

void * allocate_pool_block();
M2C_UNK memset_001258f8();
s32 queue_file_read_by_id();
extern char D_0046EA48[];

void *FUN_0029e870(void *arg0, s32 arg1, s32 arg2, s32 arg3)
{
  s32 temp_v0_2;
  s32 temp_v0_3;
  s32 temp_v0_4;
  s8 *new_var;
  void *new_var2;
  s32 temp_v0_5;
  s32 temp_v0_6;
  s32 var_s3;
  void *temp_v0;
  new_var2 = allocate_pool_block(0x2C0, 0, D_0046EA48, 0xAC);
  var_s3 = arg1;
  temp_v0 = new_var2;
  memset_001258f8(temp_v0, 0, 0x2C0);
  *((s8 *) (((s8 *) temp_v0) + 0x2B8)) = 0;
  *((s8 *) (((s8 *) temp_v0) + 0x2B9)) = 0;
  new_var = (s8 *) temp_v0;
  if (arg0 != ((void *) 0))
  {
    *((void **) (new_var + 0)) = arg0;
    *((s32 *) (new_var + 0x2A0)) = (s32) (*((s32 *) (((s8 *) arg0) + 0x20)));
  }
  else
  {
    temp_v0_2 = queue_file_read_by_id(0xEFA, 0, 1);
    *((s32 *) (new_var + 0x2B0)) = temp_v0_2;
    *((s32 *) (new_var + 0x2A0)) = temp_v0_2;
    temp_v0_3 = queue_file_read_by_id(0xEFB, 0, 1);
    var_s3 = 0xEF9;
    *((s32 *) (new_var + 0x2B4)) = temp_v0_3;
    *((s32 *) (new_var + 0x2A0)) = temp_v0_3;
  }
  if (var_s3 != (-1))
  {
    temp_v0_4 = queue_file_read_by_id(var_s3, 0, 1);
    *((s32 *) (new_var + 0x294)) = temp_v0_4;
    *((s32 *) (new_var + 0x2A0)) = temp_v0_4;
  }
  if (arg2 != (-1))
  {
    temp_v0_5 = queue_file_read_by_id(arg2, 0, 1);
    *((s32 *) (new_var + 0x298)) = temp_v0_5;
    *((s32 *) (new_var + 0x2A0)) = temp_v0_5;
  }
  if (arg3 != (-1))
  {
    temp_v0_6 = queue_file_read_by_id(arg3, 0, 1);
    *((s32 *) (new_var + 0x29C)) = temp_v0_6;
    *((s32 *) (new_var + 0x2A0)) = temp_v0_6;
  }
  return temp_v0;
  *((s32 *) (new_var + 0x2B4)) = temp_v0_3;
  *((s32 *) (new_var + 0x2B9)) = 0;
}

