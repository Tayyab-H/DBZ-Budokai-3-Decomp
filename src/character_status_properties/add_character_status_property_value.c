#include "m2c_prelude.h"

extern s32 D_00470570;

void add_character_status_property_value(u8 *arg0, s32 arg1, s64 arg2)
{
  s32 var_a3;
  s32 new_var;
  u8 *temp_a1;
  new_var = D_00470570;
  if ((*((s8 *) (((s8 *) arg0) + 0x2015))) != 0)
  {
    var_a3 = *((s32 *) (((s8 *) (*((u8 **) (((s8 *) arg0) + 0x1358)))) + 0x1350));
  }
  else
  {
    var_a3 = *((s32 *) (((s8 *) arg0) + 0x1350));
  }
  temp_a1 = (unsigned char *) ((arg1 * 2) + (new_var + (var_a3 * 0x48)));
  *((s16 *) (temp_a1 + 0x897E)) += (s16)arg2;
}

