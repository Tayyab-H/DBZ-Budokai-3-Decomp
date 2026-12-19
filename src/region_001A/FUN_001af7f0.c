#include "m2c_prelude.h"

s32 queue_file_read_by_id();
extern s32 D_0046FD84;
extern s32 D_00470570;

s32 FUN_001af7f0(void)
{
  s32 var_v0;
  s32 *new_var;
  u8 *temp_s0;
  new_var = &D_0046FD84;
  var_v0 = 0;
  temp_s0 = (unsigned char *) (D_00470570 + 0x810);
  if ((*new_var) != (-1))
  {
    var_v0 = queue_file_read_by_id(*new_var, 0, 1);
    *((s32 *) (((s8 *) temp_s0) + 0x1C)) = var_v0;
  }
  return var_v0;
}

