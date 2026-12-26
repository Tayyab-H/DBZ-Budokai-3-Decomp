#include "m2c_prelude.h"

void FUN_001abd30(void *);
void advance_character_frame_state_with_unit_scale(void *, s32);
u32 apply_character_animation_distance_delta(f32, void *, u32);
void enqueue_character_animation_state_value(void *, s32);
void record_character_animation_status_event(s32,void *);
void reset_character_animation_action_state(void *);
s32 select_character_render_action_callback(u8 *);
s32 select_character_render_callback_from_animation_state(void *);
void set_character_animation_transform(void *);
extern void (*D_00468460[])(void *);

void FUN_001b2820(u8 *arg0)
{
  s32 temp_a1;
  s32 temp_a2;
  s32 temp_v1_2;
  s32 var_v0;
  s16 temp_v1;
  u8 *temp_a0;
  advance_character_frame_state_with_unit_scale(arg0, 0);
  if (((*((s16 *) (((s8 *) arg0) + 0x1A5C))) == 0) && ((*((s32 *) (((s8 *) arg0) + 0x1554))) == 0))
  {
    temp_a0 = *((u8 **) (((s8 *) arg0) + 0x17A0));
    if ((*((s32 *) (((s8 *) temp_a0) + 8))) & 1)
    {
      apply_character_animation_distance_delta((f32)*((s16 *) (temp_a0+0x12)), arg0, 0);
    }
    *((s16 *) (arg0 + 0x1A5C)) = 1;
  }
  if ((*((s32 *) (arg0 + 0xC64))) != 0)
  {
    temp_v1 = (*((s16 *) (arg0 + 0xCB4))) + 1;
    *((s16 *) (arg0 + 0xCB4)) = temp_v1;
    if (temp_v1 < (*((s8 *) (arg0 + 0x2014))))
    {
      if (apply_character_animation_distance_delta(10.0f,arg0,2) != 0)
      {
        temp_a2 = (*((s16 *) (arg0 + 0xCB4))) & 1;
        temp_a1 = (temp_a2) ? (2) : (1);
        *((s32 *) (((s8 *) arg0) + 0xB70)) = (s32) ((*((s32 *) (((s8 *) arg0) + 0xB78))) + temp_a1);
        reset_character_animation_action_state(arg0);
        *((s32 *) (arg0 + 0xCA4)) = 0x3DCCCCCD;
        *((s32 *) (arg0 + 0xCA8)) = 0x3E99999A;
        return;
      }
      *((s16 *) (arg0 + 0xCB4)) = (s16) (*((s8 *) (arg0 + 0x2014)));
      goto block_10;
    }
    block_10:
    *((f32 *) (arg0 + 0xC58)) = (f32) (*((s32 *) (arg0 + 0xC5C)));

    temp_v1_2 = *((s32 *) (arg0 + 0xC54));
    { u8 *animation=*(u8 **)(arg0+0xB88); s32 bank_index=(temp_v1_2>>16)-1; u8 **banks=(u8 **)(animation+0x46C); temp_a0=banks[bank_index]; }
    temp_a0 = *(u8 **)(temp_a0+0x14);
    {u32 key_offset; u32 key_address; key_offset=(temp_v1_2&0xffff)*16; key_address=key_offset+(u32)temp_a0; *(s32 *)(arg0+0xC5C)=*(s32 *)(key_address+8);}
    if ((*((f32 *) (arg0 + 0xC58))) < ((f32) (*((s32 *) (arg0 + 0xC5C)))))
    {
      *((s32 *) (arg0 + 0xC64)) = 0;
    }
    goto block_12;
  }
  block_12:
  if ((*((s32 *) (arg0 + 0xC64))) != 0)
  {
    *((s32 *) (arg0 + 0x1864)) = 1;
    if (((*((s8 *) (arg0 + 0x1FF9))) != 0) && ((((*((f32 *) (arg0 + 0x44))) - (*((f32 *) (((s8 *) (*((u8 **) (arg0 + 0xBB4)))) + 0xC)))) - (*((f32 *) (arg0 + 0x1844)))) <= 0.0f))
    {
      temp_a0 = arg0+0xCA8;
      *((s8 *) (arg0 + 0x1FF9)) = 0;
      *((s32 *) (arg0 + 0x1864)) = (*((s32 *) (arg0 + 0x1864))) | 8;
      *((s32 *) (arg0 + 0xCA4)) = 0x3F000000;
      *(s32 *)temp_a0 = 0x3E4CCCCD;
    }
    set_character_animation_transform(arg0);
    if ((((*((s16 *) (arg0 + 0x13A4))) + 1) - 1) > (0 - 1))
    {
      var_v0 = select_character_render_action_callback(arg0);
    }
    else
    {
      var_v0 = select_character_render_callback_from_animation_state(arg0);
    }
    if (var_v0 == 0)
    {
      *((s16 *) (arg0 + 0xCB4)) = 1;
    }
    else
    {
      *((s16 *) (arg0 + 0xCB4)) = 0;
    }
    *((s8 *) (arg0 + 0x2004)) = 1;
    *((s8 *) (arg0 + 0x1FFB)) = 1;
    if (var_v0 != 0xF)
    {
      *((s16 *) (arg0 + 0xCB6)) = 0;
    }
    *((s8 *) (arg0 + 0x2006)) = 0;
    D_00468460[var_v0](arg0);
    record_character_animation_status_event(1, arg0);
    FUN_001abd30(arg0 + 0x1360);
    enqueue_character_animation_state_value(arg0, -2);
  }

}






