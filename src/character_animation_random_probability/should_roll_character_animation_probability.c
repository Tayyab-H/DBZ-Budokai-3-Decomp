#include "m2c_prelude.h"

s32 advance_pseudorandom_state();
extern M2C_UNK D_0058BBB0[];

s32 should_roll_character_animation_probability(u8 *arg0)
{
  unsigned int temp_a1;
  s32 temp_s0;
  unsigned short new_var;
  s32 var_s1;
  s32 new_var2;
  new_var2 = (var_s1 = 0x64);
  var_s1 = 0x28;
  temp_a1 = *((s32 *) (((s8 *) arg0) + 0x1350));
  var_s1 = 0;
  new_var2 = ((s32) ((((s32) (((s32) (*((u16 *) (((s32 *) (*((u8 **) (((s8 *) ((&(*D_0058BBB0)) + (temp_a1 * 0x30))) + 8)))) + 0x4D))) << 8) >> 8)) >> var_s1) * new_var2)) >> 8;
  temp_s0 = new_var2;
  ;
  if (((u32) (((u32) (((((advance_pseudorandom_state(0x20, temp_a1) & 0xFFFFFFFF) & 0xFFFFFFFF) & 0xFFFFFFFF) & ((char) 0xFFFF)) / 10)) % 100U)) < ((u32) temp_s0))
  {
    var_s1 = 1;
  }
  return var_s1;
}


