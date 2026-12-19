#include "m2c_prelude.h"

s32 queue_file_read_by_id();
extern s32 D_0046A470[4];
extern s32 D_00470698;
extern s32 D_004706A0;

s32 FUN_0021b540(void)
{
  s32 *var_s1;
  u32 *p;
  s32 var_s0;
  s32 temp_v0;

  var_s0 = 0;
  p = &D_0046A470[0];
  var_s1 = &D_00470698;
  temp_v0 = queue_file_read_by_id((p[1] << 16) | p[0], 0, 0);
  if (temp_v0 != 0)
  {
    *var_s1 = temp_v0;
    var_s0 = temp_v0;
  }
  temp_v0 = queue_file_read_by_id(0x10001, 0, 0);
  if (temp_v0 != 0)
  {
    D_004706A0 = temp_v0;
    var_s0 = temp_v0;
  }
  return var_s0;
}
