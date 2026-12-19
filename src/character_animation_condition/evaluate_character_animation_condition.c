#include "m2c_prelude.h"
s32 evaluate_character_resource_selector(u8 *, s32);
extern u8 *D_00470570;
extern u8 D_004E0660[];
void evaluate_character_animation_condition(u8 *arg0, u32 arg1)
{
  u8 *temp_s0;
  f32 *new_var2;
  f32 value;
  s32 *new_var3;
  s32 temp_a2;
  s32 var_v1;
  s32 var_t0;
  u8 *var_a3;
  s16 temp_a1;
  s32 var_a1;
  temp_s0 = D_00470570;
  if ((((*((s32 *) (temp_s0 + 0x88F8))) != 5) && ((*((s16 *) (temp_s0 + 0x7FA))) == arg1)) && ((*((s16 *) (arg0 + 0x13A4))) > (-1)))
  {
    temp_a2 = *((s16 *) (temp_s0 + 0x7FC));
    new_var2 = arg0;
    var_v1 = 0;
    switch (arg1)
    {
      case 1:
        if ((*((u8 *) ((D_004E0660 + (temp_a2 * 40)) + 0xA))) & 3)
      {
        var_a3 = *((u8 **) (arg0 + 0x1CF4));
        temp_a1 = *((s16 *) (var_a3 + 0x34));
        for (var_t0 = 0; var_t0 < temp_a1; var_a3 += 2, var_t0++)
        {
          if (temp_a2 == (*((s16 *) (var_a3 + 0x36))))
          {
            var_v1 = 1;
            break;
          }
        }

      }
      else
      {
        var_v1 = evaluate_character_resource_selector(new_var2, temp_a2) > 0;
      }
        break;
        new_var2 = (f32 *) (arg0 + 0x17C0);

      case 2:

      case 5:
        if (((temp_a2 == (*((s16 *) (arg0 + 0x1A58)))) || (temp_a2 == (*((s16 *) (arg0 + 0x1FF0))))) || (temp_a2 == (*((s16 *) (temp_s0 + 0x894C)))))
      {
        var_v1 = 1;
      }
        break;

      case 3:
        if ((temp_a2 == (*((s16 *) (temp_s0 + 0x894C)))) && ((*((s16 *) (temp_s0 + 0x894E))) == 1))
      {
        var_v1 = 1;
      }
        break;
        new_var3 = &temp_a2;

      case 4:
        if ((temp_a2 == (*((s16 *) (temp_s0 + 0x894C)))) && ((*((s16 *) (temp_s0 + 0x894E))) == 0))
      {
        var_v1 = 1;
      }
        break;

      case 6:
        value = (f32) temp_a2;
        if (!(value < *((f32 *) (temp_s0 + 0x8908))))
      {
        var_v1 = 1;
      }
        break;

      case 7:
        value = (f32) temp_a2;
        if (value <= *((f32 *) (temp_s0 + 0x8908)))
      {
        var_v1 = 1;
      }
        break;

      case 8:
        value = (f32) temp_a2;
        if (value <= *((f32 *) (arg0 + 0x17C0)))
      {
        var_v1 = 1;
      }
        break;

      case 9:
        if (*((s8 *) (temp_s0 + 0x8AB1)))
      {
        var_v1 = 1;
      }
        break;

    }

    if (var_v1)
    {
      u8 *new_var = D_00470570;
      if (*((s8 *) (arg0 + 0x2015)))
      {
        var_a1 = *((s32 *) ((*((u8 **) (arg0 + 0x1358))) + 0x1350));
      }
      else
      {
        var_a1 = *((s32 *) (arg0 + 0x1350));
      }
      *((s16 *) ((new_var + (var_a1 * 0x48)) + 0x89C2)) = 1;
      *((s8 *) (temp_s0 + 0x897C)) = 1;
    }
  }
}




