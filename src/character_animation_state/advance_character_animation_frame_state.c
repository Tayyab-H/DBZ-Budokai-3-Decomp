#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of advance_character_animation_frame_state (.L001E7ED8). */

void update_character_animation_event_records(u8 *, u8 *, f32);
extern u8 *D_00470570;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x0, 0x10, 0x14, 0x18, 0x1c, 0x20, 0x24, 0x28, 0x2c, 0x30, 0x34, 0x38, 0x3c, 0x40, 0x44, 0x48, 0x4c, 0x50, 0x54], gap at: 0x8. */
void advance_character_animation_frame_state(u8 *arg0, s32 arg1)
{
  f32 temp_f0;
  f32 temp_f1;
  s32 track_table_offset;
  f32 temp_f1_2;
  f32 temp_f1_3;
  f32 temp_f20;
  f32 var_f2;
  s32 temp_a0;
  s32 temp_a0_2;
  s32 temp_a1;
  s32 temp_a1_2;
  s32 temp_a1_3;
  u32 temp_v1_2;
  u32 temp_v1_3;
  u8 *temp_a2;
  s32 first_track_table_offset;
  u8 *temp_a3;
  u8 *scene;
  u8 *temp_s1;
  u8 *temp_v1;
  u8 *animation_table;
  f32 temp_f3;
  scene = D_00470570;
  if ((*((s8 *) (((s8 *) arg0) + 0x66C))) == 0)
  {
    temp_v1 = *((u8 **) (((s8 *) arg0) + 0x568));
    animation_table = *((u8 **) (arg0 + 0x538));
    temp_s1 = arg0 + 0x2D0;
    *((s32 *) (((s8 *) temp_v1) + 0xC64)) = 0;
    temp_f3 = *((f32 *) (scene + 0x88F0));
    temp_f3 = temp_f3 * (*((f32 *) (arg0 + 0x64C)));
    var_f2 = (*((f32 *) (arg0 + 0x484))) * (*((f32 *) (temp_v1 + 0x184C)));
    if ((*((s8 *) (((s8 *) scene) + 0x8AB9))) != 0)
    {
      var_f2 = 1.0f;
    }
    if ((*((s32 *) (((s8 *) (*((u8 **) (arg0 + 0x524)))) + 0x10))) & 0x20)
    {
      var_f2 *= 1.0f + (*((f32 *) (arg0 + 0x650)));
    }
    temp_f20 = var_f2 * temp_f3;
    *((f32 *) (arg0 + 0x608)) += temp_f20;
    temp_a1 = *((s32 *) (arg0 + 0x60C));
    temp_f1 = *((f32 *) (arg0 + 0x608));
    temp_f0 = (f32) temp_a1;
    if (!(temp_f1 < temp_f0))
    {
      if ((arg1 != 0) && ((*((s16 *) (arg0 + 0x666))) == 2))
      {
        *((f32 *) (arg0 + 0x608)) = (f32) (temp_a1 - 1);
        *((f32 *) (arg0 + 0x610)) = 0.0f;
      }
      else
      {
        *((s32 *) (arg0 + 0x614)) = 1;
        temp_a3 = temp_s1 + 0x90;
        temp_a2 = temp_s1 + 0xC0;
        *((s32 *) (arg0 + 0x618)) = (s32) ((*((s32 *) (arg0 + 0x618))) + 1);
        *((f32 *) (arg0 + 0x608)) = 0.0f;
        *((f32 *) (arg0 + 0x610)) = (f32) (*((s32 *) (arg0 + 0x60C)));
        *((s16 *) (((s8 *) temp_s1) + 0x1C4)) = 0;
        *((s32 *) (((s8 *) temp_s1) + 0x1BC)) = 0xBF800000;
        *((s32 *) (((s8 *) temp_s1) + 0x1B4)) = 0x3F800000;
        *((s32 *) (((s8 *) temp_s1) + 0x1B8)) = 0;
        *((s8 *) (((s8 *) temp_s1) + 0x1AE)) = 0;
        *((s8 *) (temp_s1 + 0x1AF)) = 0;
        *((s8 *) (temp_s1 + 0x1B0)) = 0;
        *((s8 *) (temp_s1 + 0x1A8)) = 0;
        *((s32 *) (temp_s1 + 0x1A0)) = 0;
        *((u8 **) (temp_s1 + 0x180)) = temp_s1;
        *((u8 **) (temp_s1 + 0x184)) = (u8 *) (temp_s1 + 0x30);
        *((u8 **) (temp_s1 + 0x188)) = (u8 *) (temp_s1 + 0x60);
        *((u8 **) (temp_s1 + 0x18C)) = temp_a3;
        *((u8 **) (temp_s1 + 0x190)) = temp_a2;
        *((u8 **) (temp_s1 + 0x194)) = (u8 *) (temp_s1 + 0xF0);
        *((u8 **) (temp_s1 + 0x198)) = (u8 *) (temp_s1 + 0x120);
        *((u8 **) (temp_s1 + 0x19C)) = (u8 *) (temp_s1 + 0x150);
        *((s8 *) (temp_s1 + 0x1A9)) = 0;
        *((s8 *) (temp_s1 + 0x1AA)) = 0;
        *((s8 *) (temp_s1 + 0x1AB)) = 0;
        *((s8 *) (temp_s1 + 0x1AC)) = 0;
        *((s8 *) (temp_s1 + 0x1AD)) = 0;
        *((s32 *) (temp_s1 + 0x244)) = 0;
        update_character_animation_event_records(temp_s1, *((u8 **) (arg0 + 0x524)), *((f32 *) (arg0 + 0x608)));
        *((s32 *) (temp_s1 + 0x1BC)) = 0xBF800000;
      }
    }
    else
    {
      *((f32 *) (arg0 + 0x610)) = (f32) (temp_f0 - temp_f1);
    }
    temp_a0 = *((s32 *) (arg0 + 0x624));
    if (temp_a0 >= 0)
    {
      temp_v1_2 = temp_a0 | 0x80000;
      first_track_table_offset = ((((s32) temp_v1_2) >> 16) - 1) * 4;
      temp_f1_2 = (*((f32 *) (arg0 + 0x628))) + temp_f20;
      temp_a1_2 = *((s32 *) (((s8 *) (((temp_v1_2 & 0xFFFF) * 0x10) + (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) ((u32)first_track_table_offset + (u32)animation_table)) + 0x46C)))) + 0x14))))) + 8));
      *((f32 *) (arg0 + 0x628)) = temp_f1_2;
      if (!(temp_f1_2 < ((f32) temp_a1_2)))
      {
        if ((arg1 != 0) && ((*((s16 *) (arg0 + 0x666))) == 2))
        {
          *((f32 *) (arg0 + 0x628)) = (f32) (temp_a1_2 - 1);
        }
        else
        {
          *((f32 *) (arg0 + 0x628)) = 0.0f;
        }
      }
    }
    temp_a0_2 = *((s32 *) (arg0 + 0x62C));
    if (temp_a0_2 >= 0)
    {
      temp_v1_3 = temp_a0_2 | 0x80000;
      track_table_offset = ((((s32)temp_v1_3) >> 16) - 1) * 4;
      temp_f1_3 = (*((f32 *) (arg0 + 0x630))) + temp_f20;
      temp_a1_3 = *((s32 *) (((s8 *) (((temp_v1_3 & 0xFFFF) * 0x10) + (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) ((u32)track_table_offset + (u32)animation_table)) + 0x46C)))) + 0x14))))) + 8));
      *((f32 *) (arg0 + 0x630)) = temp_f1_3;
      if (!(temp_f1_3 < ((f32) temp_a1_3)))
      {
        if ((arg1 != 0) && ((*((s16 *) (arg0 + 0x666))) == 2))
        {
          *((f32 *) (arg0 + 0x630)) = (f32) (temp_a1_3 - 1);
        }
        else
        {
          *((f32 *) (arg0 + 0x630)) = 0.0f;
        }
      }
    }
    *((f32 *) (arg0 + 0x63C)) = (f32) (*((f32 *) (arg0 + 0x608)));
  }
}













