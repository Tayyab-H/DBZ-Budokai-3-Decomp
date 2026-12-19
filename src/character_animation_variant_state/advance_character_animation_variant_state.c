#include "m2c_prelude.h"

u32 advance_pseudorandom_state();

void advance_character_animation_variant_state(void *arg0)
{
  s16 new_var4[2];
  s16 temp_a0_2;
  s16 temp_v1;
  volatile long new_var5;
  s8 *new_var;
  s32 var_v1;
  volatile char new_var2;
  s8 *new_var3;
  u32 temp_s1;
  temp_v1 = *((s16 *) (((s8 *) arg0) + 0x1A32));
  new_var3 = (s8 *) arg0;
  new_var = new_var3;
  if (temp_v1 < (-1))
  {
    *((s16 *) (new_var + 0x1A32)) = (s16) (*((s16 *) (((s8 *) (*((void **) (new_var + 0x1354)))) + 0x1A32)));
    new_var4[0] = *((s16 *) (new_var + 0x1A32));
    if (new_var4[0] >= 6)
    {
      *((s16 *) (new_var + 0x1A32)) = (s16) (new_var4[0] - 6);
    }
    var_v1 = (*((s16 *) (new_var + 0x1A32))) + 0xE4;
    *((s32 *) (new_var + 0xB70)) = var_v1;
    new_var = new_var3;
  }
  else
  {
    if (temp_v1 < 0)
    {
      *((s16 *) (new_var + 0x1A32)) = (s16) (*((s16 *) (((s8 *) (*((void **) (new_var + 0x1354)))) + 0x1A32)));
      temp_a0_2 = *((s16 *) (new_var + 0x1A32));
      if (temp_a0_2 >= 6)
      {
        *((s16 *) (new_var + 0x1A32)) = (s16) (temp_a0_2 - 6);
      }
      var_v1 = (*((s16 *) (new_var + 0x1A32))) + 0xDE;
      *((s32 *) (new_var + 0xB70)) = var_v1;
    }
    else
    {
      new_var4[1] = 3U;
      temp_s1 = advance_pseudorandom_state(0x20) % new_var4[1];
      *((s16 *) (new_var + 0x1A32)) = (s16) (temp_s1 + ((advance_pseudorandom_state(0x20) & 1) * 6));
      var_v1 = (*((s16 *) (new_var + 0x1A32))) + 0xD2;
      *((s32 *) (new_var + 0xB70)) = var_v1;
    }
  }
  if ((*((s16 *) (new_var + 0x1A30))) != 0)
  {
    *((s32 *) (new_var + 0xB70)) = (s32) ((*((s32 *) (new_var + 0xB70))) + 3);
  }
  *((s16 *) (new_var + 0x1A30)) = (s16) (1 - (*((s16 *) (new_var + 0x1A30))));
}



