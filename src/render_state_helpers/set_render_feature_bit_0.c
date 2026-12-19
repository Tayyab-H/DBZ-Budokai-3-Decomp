#include "m2c_prelude.h"

extern s32 D_004708C0;

void set_render_feature_bit_0(s32 arg0)
{
  short new_var;
  s32 var_v1;
  if (arg0 != 0)
  {
    new_var = (short) 0xFFFFFFFFFFFFFFFF;
    D_004708C0 = ((u32) D_004708C0) & new_var;
    var_v1 = D_004708C0 | 1;
    D_004708C0 = var_v1;
  }
  else
  {
    var_v1 = D_004708C0 & (~1);
    D_004708C0 = var_v1;
  }
}



