#include "m2c_prelude.h"

M2C_UNK FUN_00208f70();
extern void *D_005687C0[];

s32 FUN_0020a780(s32 arg0)
{
  void **temp_s0;
  void *temp_s1;
  temp_s0 = &D_005687C0[arg0];
  temp_s1 = *temp_s0;
  if (temp_s1 != ((void *) 0))
  {
    FUN_00208f70(temp_s1);
    if ((*((s32 *) (((s8 *) temp_s1) + 0x38))) < 0)
    {
      *(&D_005687C0[arg0]) = (void *) 0;
      return 1;
      *temp_s0 = (void *) 0;
    }
  }
  return 0;
  *temp_s0 = (void *) 0;
}



