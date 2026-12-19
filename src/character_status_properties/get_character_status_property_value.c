#include "m2c_prelude.h"

extern s32 D_00470570;

s16 get_character_status_property_value(void *arg0, s32 arg1)
{
  s32 var_a0;
  s32 new_var;
  new_var = D_00470570;
  if ((*((s8 *) (((s8 *) arg0) + 0x2015))) != 0)
  {
    var_a0 = *((s32 *) (((s8 *) (*((void **) (((s8 *) arg0) + 0x1358)))) + 0x1350));
  }
  else
  {
    var_a0 = *((s32 *) (((s8 *) arg0) + 0x1350));
  }
  return *((s16 *) (((s8 *) ((arg1 * 2) + (new_var + (var_a0 * 0x48)))) + 0x897E));
}

