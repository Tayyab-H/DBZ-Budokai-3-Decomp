#include "m2c_prelude.h"

M2C_UNK release_file_work_reference();
extern M2C_UNK D_005AB610[];

void FUN_002a6090(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
  s32 temp_a2;
  u8 *temp_s2;
  s32 new_var;
  temp_a2 = arg0 * 0xF0;
  temp_s2 = &(*D_005AB610);
  temp_s2 = (0, (arg1 * 0x18) + (temp_s2 + temp_a2));
  temp_a2 = *((s32 *) (((s8 *) temp_s2) + 0));
  if (temp_a2 != 0)
  {
    release_file_work_reference(new_var = temp_a2, new_var);
    *((s32 *) (((s8 *) temp_s2) + 0)) = 0;
  }
  *((s32 *) (((s8 *) temp_s2) + 0)) = arg2;
  *((s32 *) (((s8 *) temp_s2) + 4)) = arg3;
}



