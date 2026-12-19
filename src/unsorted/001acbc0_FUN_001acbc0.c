#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of FUN_001acbc0 (.L001ACFB0). */

s32 update_character_completion_state();
extern u8 *D_00470570;

typedef struct { s16 status; u8 pad[0x201E]; } ActorStatusRow;
typedef struct { s32 state; u8 pad[0x201C]; } ActorStateRow;
s32 FUN_001acbc0(void)
{
  s8 *new_var2;
  f32 temp_f0;
  s8 *new_var3;
  s32 var_s2;
  f32 temp_f3;
  s16 temp_v1_2;
  s32 temp_v1;
  s32 var_s1;
  s32 var_v0;
  s32 var_v0_2;
  u8 *temp_s3;
  u8 *temp_s4;
  s8 *new_var4;
  u8 *var_a0;
  float new_var;
  s8 *var_s0;
  temp_s4 = D_00470570;
  temp_s3 = temp_s4 + 0x830;
  new_var2 = (s8 *) temp_s4;
  if ((*((s8 *) (new_var2 + 0x8AB1))) > 0)
  {
    *((s32 *) (new_var2 + 0x88FC)) = 4;
    *((s32 *) (new_var2 + 0x8900)) = (s32) ((*((s8 *) (new_var2 + 0x8AB1))) - 1);
    *((s32 *) (new_var2 + 0x8904)) = (s32) ((s16 (*)[0x1010])(temp_s3 + 0x13A4))[*(s32 *)(new_var2 + 0x8900)][0];
    ((s32 (*)[0x808])(temp_s3 + 0x1AC4))[1 - *(s32 *)(new_var2 + 0x8900)][0] = 0;
    *((s8 *) (new_var2 + 0x8AB1)) = (s32) (-(*((s8 *) (new_var2 + 0x8AB1))));
    return 1;
  }
  var_s2 = 0;
  var_s1 = 0;
  if (0 < (*((s32 *) (new_var2 + 0x88D8))))
  {
    var_s0 = temp_s3;
    do
    {
      if (update_character_completion_state(var_s0) == 0)
      {
        var_s2 |= 1 << var_s1;
      }
      var_s1 += 1;
      var_s0 += 0x2020;
    }
    while (var_s1 < (*((s32 *) (new_var2 + 0x88D8))));
  }
  switch (var_s2)
  {
    case 2:
      *((s32 *) (new_var2 + 0x88FC)) = (*((s8 *) (temp_s3 + 0x201D))) ? 2 : 0;
      *((s32 *) (new_var2 + 0x8900)) = (s32) (*((s32 *) (((s8 *) temp_s3) + 0x1350)));
      *((s32 *) (new_var2 + 0x8904)) = (s32) (*((s16 *) (((s8 *) temp_s3) + 0x13A4)));
      break;

    case 1:
      *((s32 *) (new_var2 + 0x88FC)) = (*((s8 *) (temp_s3 + 0x403D))) ? 2 : 0;
      *((s32 *) (new_var2 + 0x8900)) = (s32) (*((s32 *) (((s8 *) temp_s3) + 0x3370)));
      *((s32 *) (new_var2 + 0x8904)) = (s32) (*((s16 *) (((s8 *) temp_s3) + 0x33C4)));
      break;

    case 3:
      *((s32 *) (new_var2 + 0x88FC)) = 1;
      *((s32 *) (new_var2 + 0x8900)) = -1;
      *((s32 *) (new_var2 + 0x8904)) = -1;
      break;

  }

  if (var_s2 != 0)
  {
    return 1;
  }
  temp_v1 = *((s32 *) (new_var2 + 0x7EC));
  if ((temp_v1 > 0) && (temp_v1 <= (s32) (*((f32 *) (new_var2 + 0x8908)))))
  {
    *((s32 *) (new_var2 + 0x88FC)) = 3;
    var_a0 = temp_s3;
    if ((*((s8 *) (((s8 *) temp_s3) + 0x2015))) != 0)
    {
      var_a0 = *((u8 **) (((s8 *) temp_s3) + 0x1354));
    }
    temp_v1_2 = *((s16 *) (new_var2 + 0x7FE));
    switch (temp_v1_2)
    {
      case 1:
        *((s32 *) (new_var2 + 0x8900)) = (s32) (*((s32 *) (((s8 *) var_a0) + 0x1350)));
        *((s32 *) (new_var2 + 0x8904)) = (s32) (*((s16 *) (((s8 *) var_a0) + 0x13A4)));
        break;

      case 2:
        *((s32 *) (new_var2 + 0x8900)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) var_a0) + 0x1354)))) + 0x1350)));
        *((s32 *) (new_var2 + 0x8904)) = (s32) (*((s16 *) (((s8 *) (*((u8 **) (((s8 *) var_a0) + 0x1354)))) + 0x13A4)));
        break;

      default:
        var_v0 = ((*((s16 *) (((s8 *) (*((u8 **) (((s8 *) temp_s3) + 0x1CF4)))) + 0x1E))) - (*((s32 *) (((s8 *) temp_s3) + 0x1894)))) - 1;
        var_v0 = var_v0 > 0 ? var_v0 : 0;
        new_var4 = (new_var3 = (s8 *) temp_s3) + 0x17C0;
        new_var = (*((f32 *) new_var4)) + (((f32) var_v0) * (*((f32 *) (((s8 *) temp_s3) + 0x17C4))));
        var_v0_2 = ((*((s16 *) (((s8 *) (*((u8 **) (((u8 *) temp_s3) + 0x3D14)))) + 0x1E))) - (*((s32 *) (new_var3 + 0x38B4)))) - 1;
        temp_f3 = new_var;
        var_v0_2 = var_v0_2 > 0 ? var_v0_2 : 0;
        temp_f0 = (*((f32 *) (((s8 *) temp_s3) + 0x37E0))) + (((f32) var_v0_2) * (*((f32 *) (((s8 *) temp_s3) + 0x37E4))));
        if (!(temp_f3 <= temp_f0))
      {
        *((s32 *) (new_var2 + 0x8900)) = *((s32 *) (temp_s3 + 0x1350));
        *((s32 *) (new_var2 + 0x8904)) = (s32) (*((s16 *) (((s8 *) temp_s3) + 0x13A4)));
      }
      else
      {
        if (temp_f3 < temp_f0)
        {
          *((s32 *) (new_var2 + 0x8900)) = (s32) (*((s32 *) (((s8 *) temp_s3) + 0x3370)));
          *((s32 *) (new_var2 + 0x8904)) = (s32) (*((s16 *) (((s8 *) temp_s3) + 0x33C4)));
        }
        else
        {
          *((s32 *) (new_var2 + 0x8900)) = -1;
          *((s32 *) (new_var2 + 0x8904)) = -1;
        }
      }
        break;

    }

    return 1;
  }
  return 0;
}



