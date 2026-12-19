#include "m2c_prelude.h"
typedef struct Obj_001B1900_a0 Obj_001B1900_a0;

/* 0x2008 bytes; used by 1 functions; e.g. arg:001B1900:arg0 */
struct Obj_001B1900_a0 {
    u8 pad_0[0x44];
    f32 unk_44; /* 0x44 */
    u8 pad_48[0xb6c];
    s8 * unk_BB4; /* 0xbb4 */
    u8 pad_BB8[0xac];
    s32 unk_C64; /* 0xc64 */
    u8 pad_C68[0x4c];
    s16 unk_CB4; /* 0xcb4 */
    s16 unk_CB6; /* 0xcb6 */
    u8 pad_CB8[0x6ec];
    s16 unk_13A4; /* 0x13a4 */
    u8 pad_13A6[0x49e];
    f32 unk_1844; /* 0x1844 */
    u8 pad_1848[0x1c];
    s32 unk_1864; /* 0x1864 */
    u8 pad_1868[0x791];
    s8 unk_1FF9; /* 0x1ff9 */
    u8 pad_1FFA[0x1];
    s8 unk_1FFB; /* 0x1ffb */
    u8 pad_1FFC[0x8];
    s8 unk_2004; /* 0x2004 */
    u8 pad_2005[0x1];
    s8 unk_2006; /* 0x2006 */
    u8 pad_2007[0x1];
};
typedef char dbz_size_check_Obj_001B1900_a0[1 - 2 * (sizeof(Obj_001B1900_a0) != 0x2008)];


M2C_UNK advance_character_frame_state_with_unit_scale();
M2C_UNK record_character_animation_status_event();
s32 select_character_render_action_callback();
s32 select_character_render_callback_from_animation_state();
M2C_UNK set_character_animation_transform();
extern s32 D_00468460[];

void FUN_001b1900(Obj_001B1900_a0 *arg0)
{
  s32 var_v0;
  advance_character_frame_state_with_unit_scale(arg0, 0);
  if (arg0->unk_C64 != 0)
  {
    arg0->unk_1864 = 1;
    if ((arg0->unk_1FF9 != 0) && (((arg0->unk_44 - (*((f32 *) (((s8 *) arg0->unk_BB4) + 0xC)))) - arg0->unk_1844) <= 0.0f))
    {
      arg0->unk_1FF9 = 0;
      arg0->unk_1864 |= 8;
    }
    set_character_animation_transform(arg0);
    if (arg0->unk_13A4 > (0 - 1))
    {
      var_v0 = select_character_render_action_callback(arg0);
    }
    else
    {
      var_v0 = select_character_render_callback_from_animation_state(arg0);
    }
    if (var_v0 == 0)
    {
      arg0->unk_CB4 = 1;
    }
    else
    {
      arg0->unk_CB4 = 0;
    }
    arg0->unk_2004 = 1;
    arg0->unk_1FFB = 1;
    if (var_v0 != 0xF)
    {
      arg0->unk_CB6 = 0;
    }
    arg0->unk_2006 = 0;
    ((M2C_UNK (*)()) (D_00468460[var_v0]))(arg0);
    record_character_animation_status_event(1, arg0);
  }
}

