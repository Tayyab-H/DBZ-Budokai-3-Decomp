#include "m2c_prelude.h"

s32 queue_file_read_by_id();
extern struct Data { u32 a; u32 b; u32 pad; } D_0046A470;
extern s32 D_00470698;

s32 FUN_0021b6f0(void)
{
  s32 var_s1;
  s32 *var_s0;
  struct Data
  {
    u32 a;
    u32 b;
    u32 pad;
  } *new_var;
  struct Data *p;
  s32 temp_v0;
  var_s1 = 0;
  new_var = &D_0046A470;
  p = new_var;
  var_s0 = &D_00470698;
  temp_v0 = queue_file_read_by_id((p->b << 16) | p->a, 0, 0);
  if (temp_v0 != 0)
  {
    *var_s0 = temp_v0;
    var_s1 = temp_v0;
  }
  return var_s1;
}

