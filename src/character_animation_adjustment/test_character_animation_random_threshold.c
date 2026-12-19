#include "m2c_prelude.h"

u32 advance_pseudorandom_state(s32);
extern u8 D_0058BBB0[];

s32 test_character_animation_random_threshold(u8 *arg0)
{
  u8 *entry = D_0058BBB0 + ((*((s32 *) (arg0 + 0x1350))) * 0xC0);
  u32 random = advance_pseudorandom_state(0x20) / 10U;
  int new_var;
  new_var = (random % 100U) < ((u32) (*((s16 *) (entry + 0x22))));
  entry[0x35] = 1;
  return new_var;
}

