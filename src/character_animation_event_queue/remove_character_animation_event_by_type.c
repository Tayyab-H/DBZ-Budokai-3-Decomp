#include "m2c_prelude.h"

void remove_character_animation_event_by_type(u8 *arg0, unsigned int arg1)
{
  s32 temp_a2;
  s8 *new_var;
  s8 *new_var2;
  u8 *temp_a2_2;
  u8 *temp_a2_3;
  int new_var3;
  s8 *new_var4;
  u8 *temp_a3;
  u8 *var_v1;
  if ((*((s8 *) (((s8 *) arg0) + 0x1A8))) > 0)
  {
    var_v1 = *((u8 **) (((s8 *) arg0) + 0x1A0));
    loop_2:
    temp_a3 = *((u8 **) (((s8 *) var_v1) + 0x20));

    new_var3 = 2;
    new_var4 = (s8 *) (((s8 *) temp_a3) + new_var3);
    if ((*new_var4) == arg1)
    {
      temp_a2 = (*((u16 *) (((s8 *) temp_a3) + 8))) & 0x10F;
      switch (temp_a2)
      {
        case 0x1:
          *((s8 *) (((s8 *) arg0) + 0x1A9)) = (s8) ((*((s8 *) (((s8 *) arg0) + 0x1A9))) - 1);
          break;

        case 0x4:
          *((s8 *) (((s8 *) arg0) + 0x1AA)) = (s8) ((*((s8 *) (((s8 *) arg0) + 0x1AA))) - 1);
          break;

        case 0x2:
          *((s8 *) (((s8 *) arg0) + 0x1AB)) = (s8) ((*((s8 *) (((s8 *) arg0) + 0x1AB))) - 1);
          break;

        case 0x8:
          *((s8 *) (((s8 *) arg0) + 0x1AC)) = (s8) ((*((s8 *) (((s8 *) arg0) + 0x1AC))) - 1);
          break;

        case 0x100:
          *((s8 *) (((s8 *) arg0) + 0x1AD)) = (s8) ((*((s8 *) (((s8 *) arg0) + 0x1AD))) - 1);
          break;

      }

      temp_a2_2 = *((u8 **) (((s8 *) var_v1) + 0x2C));
      new_var = (s8 *) arg0;
      if (temp_a2_2 != ((void *) 0))
      {
        *((u8 **) (((s8 *) temp_a2_2) + 0x28)) = (u8 *) (*((u8 **) (((s8 *) var_v1) + 0x28)));
      }
      temp_a2_3 = *((u8 **) ((new_var2 = (s8 *) var_v1) + 0x28));
      if (temp_a2_3 != ((void *) 0))
      {
        *((u8 **) (((s8 *) temp_a2_3) + 0x2C)) = (u8 *) (*((u8 **) (new_var2 + 0x2C)));
      }
      else
      {
        *((u8 **) (new_var + 0x1A0)) = (u8 *) (*((u8 **) (new_var2 + 0x2C)));
      }
      *((s8 *) (new_var + 0x1A8)) = (s8) ((*((s8 *) (new_var + 0x1A8))) - 1);
      ((u8 **)(arg0 + 0x180))[*((s8 *) (new_var + 0x1A8))] = var_v1;
      return;
    }
    var_v1 = *((u8 **) (((s8 *) var_v1) + 0x2C));
    if (var_v1 == ((void *) 0))
    {
    }
    else
    {
      goto loop_2;
    }
  }
}

