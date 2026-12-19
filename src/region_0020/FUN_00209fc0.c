#include "m2c_prelude.h"

M2C_UNK func_209FC0();

void FUN_00209fc0(void *arg0, s32 arg1)
{
  s8 *new_var;
  s32 temp_v1_2;
  s32 temp_v1_3;
  s32 temp_v1_4;
  s8 *new_var6;
  s32 temp_v1_6;
  s8 *new_var3;
  void *new_var2;
  s32 temp_v1_7;
  s32 temp_v1_8;
  s8 *new_var5;
  s32 temp_v1_9;
  void *temp_s0;
  void *temp_s0_2;
  void *temp_v1;
  s8 *new_var4;
  void *temp_v1_5;
  temp_v1 = *((void **) (((s8 *) arg0) + 0x24));
  new_var = (s8 *) arg0;
  if (temp_v1 != ((void *) 0))
  {
    *((void **) (new_var + 0x24)) = (void *) (arg1 + ((s32) temp_v1));
    temp_s0 = *((void **) (new_var + 0x24));
    temp_v1_2 = *((s64 *) ((new_var6 = (s8 *) temp_s0) + 0x24));
    if (temp_v1_2 != 0)
    {
      new_var2 = *((void **) (new_var + 0x24));
      *((s32 *) (((s8 *) (*((void **) (new_var + 0x24)))) + 0x24)) = (s32) (arg1 + temp_v1_2);
      func_209FC0(*((s32 *) (((s8 *) new_var2) + 0x24)));
    }
    temp_v1_3 = *((s64 *) (new_var6 + 0x28));
    if (temp_v1_3 != 0)
    {
      *((s32 *) (new_var6 + 0x28)) = (s32) (arg1 + temp_v1_3);
      func_209FC0(*((s32 *) (new_var6 + 0x28)), arg1);
    }
    new_var3 = (s8 *) temp_s0;
    temp_v1_4 = *((s32 *) (new_var3 + 0x2C));
    if (temp_v1_4 != 0)
    {
      *((s32 *) (new_var3 + 0x2C)) = (s32) (arg1 + temp_v1_4);
    }
  }
  temp_v1_5 = *((void **) (new_var + 0x28));
  if (temp_v1_5 != ((void *) 0))
  {
    *((void **) (((s8 *) arg0) + 0x28)) = (void *) (arg1 + ((s32) temp_v1_5));
    temp_s0_2 = *((void **) (new_var + 0x28));
    new_var5 = (s8 *) temp_s0_2;
    temp_v1_6 = *((s64 *) (new_var5 + 0x24));
    new_var4 = new_var5;
    if (temp_v1_6 != 0)
    {
      *((s32 *) (((s8 *) temp_s0_2) + 0x24)) = (s32) (arg1 + temp_v1_6);
      func_209FC0(*((s32 *) (new_var5 + 0x24)), arg1);
    }
    temp_v1_7 = *((s64 *) (new_var4 + 0x28));
    if (temp_v1_7 != 0)
    {
      *((s32 *) (new_var4 + 0x28)) = (s32) (arg1 + temp_v1_7);
      func_209FC0(*((s32 *) (new_var4 + 0x28)), arg1);
    }
    temp_v1_8 = *((s32 *) (((s8 *) temp_s0_2) + 0x2C));
    if (temp_v1_8 != 0)
    {
      *((s32 *) (new_var5 + 0x2C)) = (s32) (arg1 + temp_v1_8);
    }
  }
  temp_v1_9 = *((s32 *) (((s8 *) arg0) + 0x2C));
  if (temp_v1_9 != 0)
  {
    *((s32 *) (new_var + 0x2C)) = (s32) (arg1 + temp_v1_9);
  }
}

