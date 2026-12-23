#include "m2c_prelude.h"

s32 FUN_00143d60(s32, s32, s32, s32);
s32 FUN_00143f20(s32, s32, f32);
u32 query_render_animation_mask(void *, f32);
extern M2C_UNK D_0046B7D8[];
extern M2C_UNK D_0046B7E8[];
extern M2C_UNK D_0046B7F8[];
extern M2C_UNK D_0046B808[];
extern f32 D_004703BC;
extern u8 *D_00470824;
extern f32 D_004E0614[];

void FUN_00284380(void)
{
  s32 temp_a0;
  s32 *mode_ptr;
  s32 *new_var4;
  s32 *current;
 s32 temp_a0_2;
  u8 *clip_slot;
  u8 *moving_clock;
  s32 temp_a0_3;
  s32 temp_a2;
  s32 temp_a2_2;
  s32 temp_v1;
  s32 any_active;
  s32 var_s1;
  s32 var_s0;
  u8 *temp_v1_2;
  temp_v1_2 = D_00470824;
  new_var4 = (s32 *) (temp_v1_2 + 4);
  if (*new_var4 > 1)
  {
    if (*new_var4 == 2)
    {
      *new_var4 = 3;
      *((s32 *) (((s8 *) D_00470824) + 0x40)) = 0;
    }
    if (*(mode_ptr = (s32 *) (D_00470824 + 4)) == 6)
    {
      *mode_ptr = 7;
      *((s32 *) (((s8 *) D_00470824) + 0x40)) = 0;
      clip_slot = D_00470824;
      *((s32 *) (clip_slot + 0x50)) = 0;
      *((s32 *) (clip_slot + 0x48)) = D_0046B7F8[*((s32 *) (D_00470824 + 8))];
      clip_slot = D_00470824;
      *((s32 *) (clip_slot + 0x80)) = 0;
      *((s32 *) (clip_slot + 0x78)) = D_0046B808[*((s32 *) (D_00470824 + 8))];
    }
    any_active = 0;
    var_s1 = 0;
    var_s0 = 0;
    do
    {
      temp_v1_2 = D_00470824 + var_s0;
      *((s32 *) (temp_v1_2 + 0x50)) += 1;
      clip_slot = D_00470824;
      if (query_render_animation_mask((*((void ***) (*((u8 **) (clip_slot + 0x30)) + 0x1C)))[*((s32 *) (temp_v1_2 + 0x48))], (f32) *((s32 *) (temp_v1_2 + 0x50)) * D_004703BC) != 0xFF)
      {
        any_active = 1;
      }
      var_s0 += 0x30;
      var_s1 += 1;
    }
    while (var_s1 < 2);
    if (any_active == 0)
    {
      temp_a0 = *(mode_ptr = (s32 *) (D_00470824 + 4));
      switch (temp_a0)
      {
        case 3:
          *mode_ptr = 4;
          clip_slot = D_00470824;
          *((s32 *) (clip_slot + 0x50)) = 0;
          *((s32 *) (clip_slot + 0x48)) = D_0046B7D8[*((s32 *) (D_00470824 + 8))];
          clip_slot = D_00470824;
          *((s32 *) (clip_slot + 0x80)) = 0;
          *((s32 *) (clip_slot + 0x78)) = D_0046B7E8[*((s32 *) (D_00470824 + 8))];
          break;

        case 7:
          *mode_ptr = 1;
          *((s32 *) (((s8 *) D_00470824) + 0x54)) = 1;
          *((s32 *) (((s8 *) D_00470824) + 0x84)) = 1;
          break;

      }

    }
    temp_v1_2 = (s8 *) D_00470824;
    if ((*((s32 *) (temp_v1_2 + 0xC))) != (*((s32 *) (temp_v1_2 + 0x10))))
    {
      *((s32 *) (D_00470824 + 4)) = 5;
      ;
      moving_clock = D_00470824;
      new_var4 = (s32 *) (moving_clock + 0xC);
      current = (s32 *) (moving_clock + 0xC);
      temp_a0_2 = *current;
      if (temp_a0_2 >= *((s32 *) (moving_clock + 0x10)))
      {
        *new_var4 = (s32)((u32)*current - (u32)*((s32 *) (moving_clock + 0x1C)));
        temp_a2 = *((s32 *) ((temp_v1_2 = D_00470824) + 0x10));
        if (*(new_var4 = (s32 *) (temp_v1_2 + 0xC)) <= temp_a2)
        {
          *new_var4 = temp_a2;
          *((s32 *) (D_00470824 + 4)) = 4;
          FUN_00143f20(0, 0, *D_004E0614);
          if (!((*D_004E0614) <= 0.0f))
          {
            FUN_00143d60(0, 0, 0xF, 0);
          }
        }
        else
        {
          temp_a0_3 = *((s32 *) (temp_v1_2 + 0x40));
          *((s32 *) (temp_v1_2 + 0x40)) = temp_a0_3 + 1;
          if ((temp_a0_3 % 10) == 0)
          {
            FUN_00143f20(0, 0, *D_004E0614);
            if (!((*D_004E0614) <= 0.0f))
            {
              FUN_00143d60(0, 0, 0xE, 0);
            }
            *((s32 *) (((s8 *) D_00470824) + 0x40)) = 1;
          }
        }
      }
      else
      {
        *new_var4 = (s32)((u32)temp_a0_2 + (u32)*((s32 *) (moving_clock + 0x1C)));
        temp_a2_2 = *((s32 *) ((temp_v1_2 = D_00470824) + 0x10));
        if (*(new_var4 = (s32 *) (temp_v1_2 + 0xC)) >= temp_a2_2)
        {
          *new_var4 = temp_a2_2;
          *((s32 *) (((s8 *) D_00470824) + 4)) = 4;
          FUN_00143f20(0, 0, *D_004E0614);
          if (!((*D_004E0614) <= 0.0f))
          {
            FUN_00143d60(0, 0, 0xF, 0);
          }
        }
        else
        {
          temp_v1 = *((s32 *) (temp_v1_2 + 0x40));
          *((s32 *) (temp_v1_2 + 0x40)) = temp_v1 + 1;
          if ((temp_v1 % 10) == 0)
          {
            FUN_00143f20(0, 0, *D_004E0614);
            if (!(*D_004E0614 <= 0.0f))
            {
              FUN_00143d60(0, 0, 0xE, 0);
            }
            *((s32 *) (((s8 *) D_00470824) + 0x40)) = 1;
          }
        }
      }
    }
    if (*(new_var4 = (s32 *) (D_00470824 + 0xC)) < 0)
    {
      *new_var4 = 0;
      *((s32 *) (((s8 *) D_00470824) + 0x10)) = 0;
      *((s32 *) (((s8 *) D_00470824) + 4)) = 4;
      FUN_00143f20(0, 0, *D_004E0614);
      if (!((*D_004E0614) <= 0.0f))
      {
        FUN_00143d60(0, 0, 0xF, 0);
      }
    }
    if (*(new_var4 = (s32 *) (D_00470824 + 0xC)) > 0xF1B30)
    {
      *new_var4 = 0xF1B30;
      *((s32 *) (D_00470824 + 0x10)) = 0xF1B30;
      *((s32 *) (D_00470824 + 4)) = 4;
      FUN_00143f20(0, 0, *D_004E0614);
      if (!((*D_004E0614) <= 0.0f))
      {
        FUN_00143d60(0, 0, 0xF, 0);
      }
    }
  }
}














