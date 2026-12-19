#include "m2c_prelude.h"

void * FUN_0021c620();
M2C_UNK FUN_0023aa50();

void FUN_00225d40(void *arg0)
{
  s16 temp_a0;
  s8 *new_var3;
  s32 temp_v1;
  s8 *new_var2;
  int new_var4;
  void *temp_s1;
  void *temp_v0;
  void *new_var;
  new_var = FUN_0021c620(*((s32 *) (((s8 *) arg0) + 0)));
  temp_s1 = new_var;
  new_var2 = (s8 *) arg0;
  new_var3 = (s8 *) temp_s1;
  temp_v0 = FUN_0021c620(*((s32 *) (new_var2 + 4)));
  temp_v1 = *((s32 *) (((s8 *) temp_v0) + 0));
  if (temp_v1 & 8)
  {
    *((s32 *) (((s8 *) temp_v0) + 0)) = (s32) (temp_v1 & (~8));
    *((s32 *) (((s8 *) temp_v0) + 8)) = 0;
    *((s32 *) (((s8 *) temp_v0) + 0xC)) = 0;
  }
  FUN_0023aa50(*((s32 *) (new_var2 + 4)), *((s32 *) (new_var2 + 8)));
  *((s32 *) (((s8 *) temp_v0) + 0)) = (s32) ((*((s32 *) (((s8 *) temp_v0) + 0))) | 0x1004);
  *((s32 *) (((s8 *) temp_v0) + 8)) = (s32) ((*((s32 *) (((s8 *) temp_v0) + 8))) + (*((s32 *) (new_var2 + 8))));
  *((s32 *) (((s8 *) temp_v0) + 0xC)) = (s32) ((*((s32 *) (((s8 *) temp_v0) + 0xC))) + (*((s32 *) (new_var2 + 8))));
  *((s16 *) (((s8 *) temp_s1) + 0x52)) = (new_var4 = (s16) (*((s32 *) (new_var2 + 8))));
  *((s16 *) (((s8 *) temp_s1) + 0x54)) = (s16) (*((s32 *) (((s8 *) temp_v0) + 0xC)));
  temp_a0 = *((s16 *) (new_var3 + 0x54));
  if ((*((s16 *) (new_var3 + 0x56))) < temp_a0)
  {
    *((s16 *) (((s8 *) temp_s1) + 0x56)) = temp_a0;
  }
}


