#include "m2c_prelude.h"

M2C_UNK mask_and_set_render_feature_flags();

s32 set_render_feature_bit_2_from_command(void *arg0, void *arg1)
{
  unsigned long new_var;
  ;
  if ((*(*((s32 **) (((s8 *) arg1) + 0x2C)))) != 0)
  {
    mask_and_set_render_feature_flags(-5, 0);
  }
  else
  {
    mask_and_set_render_feature_flags(-1, 4);
  }
  return 1;
}


