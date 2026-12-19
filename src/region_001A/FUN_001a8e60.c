#include "m2c_prelude.h"
s32 FUN_001ddd30();
s32 FUN_001ddd40();
s32 FUN_001e19b0();
s32 FUN_001e1b40();
s32 FUN_001e1e80();
s32 apply_character_animation_distance_delta(u8 *, f32, s32);
s32 is_character_animation_transition_eligible();
s32 test_character_animation_event_condition();
extern u8 *D_00470570;
typedef struct { s32 flags; u8 pad[12]; } Entry;
typedef struct { u8 pad[0x1F8]; Entry entries[1]; } EntryBase;

s32 FUN_001a8e60(u8 *arg0, u8 *arg1)
{
  s16 temp_s4;
  s32 temp_s1;
  s32 temp_v1;
  s32 var_s0;
  s32 var_v0;
  s32 var_v0_2;
  u8 *new_var;
  s32 index;
  u8 *base;
  temp_s1 = *((s32 *) (arg0 + 8));
  var_s0 = 1;
  if (temp_s1 & 0x10)
  {
    temp_s4 = *((s16 *) (arg0 + 0x14));
    if (temp_s4 != FUN_001ddd40(arg1))
    {
      return 0;
    }
  }
  temp_v1 = 0;
  if ((temp_s1 & 0x40) && (is_character_animation_transition_eligible(arg1) == temp_v1))
  {
    return temp_v1;
  }
  if ((temp_s1 & 0x80) && (FUN_001e1b40(arg1) == temp_v1))
  {
    return temp_v1;
  }
  if ((temp_s1 & 0x100) && (FUN_001e19b0(arg1) == temp_v1))
  {
    return temp_v1;
  }
  if ((temp_s1 & 0x70000000) && ((*((s8 *) (arg1 + 0x2015))) != temp_v1))
  {
    return temp_v1;
  }
  if (temp_s1 & 8)
  {
    if (D_00470570 != ((void *) temp_v1))
    {
      var_v0 = (*((s32 *) (D_00470570 + 0x8AA8))) & 0x200;
    }
    else
    {
      var_v0 = temp_v1;
    }
    if (var_v0 != temp_v1)
    {
      return temp_v1;
    }
    goto block_26;
  }
  block_26:
  if (temp_s1 & 0x800)
  {
    index = *((s32 *) (arg1 + 0x175C));
    base = arg1 + 0x1360;
    new_var = base;
    if (!((*((s32 *) (((index << 4) + ((s32) new_var)) + 0x1F8))) & 4))
    {
      return temp_v1;
    }
  }

  if ((temp_s1 & 0x1000) && (!((*((s16 *) (arg0 + 0x14))) & ((1 << FUN_001ddd30(arg1)) & 0xFF))))
  {
    return temp_v1;
  }
  switch (temp_s1 & 0x407)
  {
    case 1:
      var_s0 = apply_character_animation_distance_delta(arg1, (f32) (*((s16 *) (arg0 + 0x12))), 2);
      break;

    case 2:
      var_s0 = test_character_animation_event_condition(arg1, *((s16 *) (arg0 + 0x10)), 2);
      break;

    case 4:
      var_s0 = FUN_001e1e80(arg1);
      break;
      var_s0 = temp_v1;

    case 0x400:
      var_v0_2 = D_00470570 ? (*((s32 *)(D_00470570 + 0x8AA8)) & 0x80) : 0;
      if (var_v0_2 != 0)
    {
      var_s0 = 0;
    }
    else
    {
      var_s0 = !(*((s8 *) (arg1 + 0x2010)));
    }
      break;

  }

  return var_s0;
}


