#include "m2c_prelude.h"
void FUN_001d7cc0(u8 *, s32);
s32 count_character_animation_selector_matches(s32, s32);
extern s32 D_004693C0[];
extern u8 *D_00470570;
extern u8 D_004E0660[];
void advance_character_animation_transition_timer(u8 *arg0)
{
  f32 var_f21;
  f32 new_var;
  f32 temp_f20;
  f32 var_f3;
  f32 var_f1;
  f32 temp_f1;
  u8 *context = D_00470570;
  u8 *anim;
  s32 i;
  u8 *p;
  s32 count;
  u8 *entry;
  s32 frame;
  s32 *table;
  s32 selector;
  s32 result;
  if ((*((f32 *) (arg0 + 0x1A40))) <= 0.0f)
  {
    return;
  }
  p = *((u8 **) (arg0 + 0x1CF4));
  anim = *((u8 **) (arg0 + 0xBB0));
  selector = *((s32 *) (arg0 + 0x1CFC));
  frame = *((s16 *) (p + 0x16));
  table = D_004693C0;
  if (frame < 0)
  {
    frame = *((s32 *) (arg0 + 0xBA4));
  }
  for (; table[0] != (-1); table += 3)
  {
    if ((selector == table[0]) && (frame >= table[1]))
    {
      result = table[2];
      goto found;
    }
  }

  result = 0;
  found:
  if (result == 1)
  {
    return;
  }

  {
    s32 rate = *((s16 *) (anim + 0xC));
    f32 scale = *((f32 *) (context + 0x88F0));
    f32 speed = *((f32 *) (arg0 + 0x1A44));
    f32 divisor = 100.0f;
    f32 ratef = (f32) rate;
    new_var = ratef;
    var_f21 = new_var / divisor;
    temp_f20 = scale * speed;
  }
  if (((*((s16 *) anim)) != 0) && (count_character_animation_selector_matches(0, 0x1B) > 0))
  {
    var_f21 *= 2.0f;
  }
  if ((*((s8 *) (arg0 + 0x2010))) != 0)
  {
    p = *((u8 **) (arg0 + 0x1CF4));
    var_f3 = 100.0f;
    frame = *((s16 *) (p + 0x34));
    for (i = 0; i < frame; i++, p += 2)
    {
      entry = D_004E0660 + ((*((s16 *) (p + 0x36))) * 0x28);
      if ((*((u8 *) (entry + 0x15))) == 0x17)
      {
        var_f3 -= (((f32) (*((s16 *) (entry + 0x16)))) * (100.0f + (*((f32 *) (arg0 + 0x1FB8))))) / 100.0f;
      }
    }

    var_f1 = (2.0f * var_f3) / 100.0f;
    if (var_f1 <= 0.0f)
    {
      goto nonpositive;
    }
    if (((!p) && (!p)) && (!p))
    {
    }
    p = *((u8 **) (arg0 + 0x1CF4));
    goto positive;
    nonpositive:
    var_f1 = 0.0f;

    positive:
    ;

    ;
    ;
    var_f21 *= var_f1;
  }
  temp_f1 = (*((f32 *) (arg0 + 0x1A40))) - (temp_f20 * var_f21);
  *((f32 *) (arg0 + 0x1A40)) = temp_f1;
  if (temp_f1 <= 0.0f)
  {
    *((f32 *) (arg0 + 0x17D0)) = 0.0f;
    *((s8 *) (arg0 + 0x200F)) = 1;
    if ((*((s8 *) (arg0 + 0x2010))) != 0)
    {
      FUN_001d7cc0(arg0, 1);
    }
  }
}



