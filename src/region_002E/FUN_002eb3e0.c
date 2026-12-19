#include "m2c_prelude.h"

void FUN_002e9b90(s32);
void FUN_002e9ba0(s32);
void FUN_002eac30(void);
s32 acquire_render_record_node(s32, float);
void advance_render_animation_node(s32, float);
M2C_UNK dispatch_character_state_action();
void set_resource_translation_context(s32, s32);
extern u8 *D_00457E50[];
extern s32 D_00470238;
extern u8 *D_00470570;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_00470958;

void FUN_002eb3e0(s32 arg0, u32 arg1)
{
  s32 temp_a0;
  u32 temp_v1;
  s16 *new_var3;
  u8 *new_var;
  u8 *new_var4[2];
  u8 *new_var2;
  u8 *temp_s1;
  new_var4[1] = D_00470958;
  if (new_var4[1] != 0)
  {
    *((s32 *) (new_var4[1] + 0)) = arg0;
    *((u8 **) (new_var4[1] + 0x14)) = D_00457E50[arg0] + (arg1 * 12);
    *((s32 *) (new_var4[1] + 0x18)) = 0;
    *((s32 *) (new_var4[1] + 0x1C)) = 0;
    *((s32 *) (new_var4[1] + 0x20)) = 0;
    *((s32 *) (new_var4[1] + 0xC)) = -1;
    *((s32 *) (new_var4[1] + 0x48)) = *(*((s32 **) (new_var4[1] + 0x14)));
    *((s32 *) (new_var4[1] + 0x24)) = 0;
    temp_v1 = *((s16 *) ((*((u8 **) (new_var4[1] + 0x14))) + 8));
    temp_s1 = D_00470570 + 0x830;
    temp_v1 += 0x2D8;
    if ((*((s32 *) (temp_s1 + 0xB70))) != temp_v1)
    {
      *((s16 *) (temp_s1 + 0xCB4)) = 1;
      *((s32 *) (temp_s1 + 0xB70)) = temp_v1;
      *((s16 *) (temp_s1 + 0xCB6)) = 1;
      dispatch_character_state_action(temp_s1, 0xF);
      *((float *) (temp_s1 + 0xCA4)) = 1.0f;
      *((s32 *) (temp_s1 + 0xCA8)) = 0;
    }
    temp_a0 = *((s16 *) ((*((u8 **) (new_var4[1] + 0x14))) + 0xA));
    new_var4[0] = D_00470570 + 0x2850;
    temp_a0 += 0x2D8;
    if ((*((s32 *) (new_var4[0] + 0xB70))) != temp_a0)
    {
      *((s16 *) (new_var4[0] + 0xCB4)) = 1;
      *((s32 *) (new_var4[0] + 0xB70)) = temp_a0;
      *((s16 *) (new_var4[0] + 0xCB6)) = 1;
      dispatch_character_state_action(new_var4[0], 0xF);
      *((float *) (new_var4[0] + 0xCA4)) = 1.0f;
      *((s32 *) (new_var4[0] + 0xCA8)) = 0;
    }
    FUN_002e9ba0(0);
    FUN_002e9b90(0);
    FUN_002eac30();
    if ((*((s32 *) (new_var4[1] + 8))) == 0)
    {
      *((s32 *) (new_var4[1] + 8)) = acquire_render_record_node(*((s32 *) ((*((u8 **) ((*((u8 **) (new_var4[1] + 0x50))) + 0x1C))) + 0xC0)), 0.0f);
      arg0 = *((s32 *) (new_var4[1] + 0x54));
      D_00470704 = arg0;
      D_0047070C = 0x05000000;
      D_00470708 = 0;
      set_resource_translation_context(arg0, 0x05000000);
      D_00470238 = 0;
      advance_render_animation_node(*((s32 *) (new_var4[1] + 8)), 0.0f);
    }
  }
}


