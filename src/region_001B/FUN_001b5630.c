#include "m2c_prelude.h"
#include "character_animation_action_abi.h"
typedef struct Obj_001B5630_a0 Obj_001B5630_a0;

/* 0x2014 bytes; used by 1 functions; e.g. arg:001B5630:arg0 */
struct Obj_001B5630_a0 {
    u8 pad_0[0xb70];
    s32 unk_B70; /* 0xb70 */
    u8 pad_B74[0x130];
    f32 unk_CA4; /* 0xca4 */
    f32 unk_CA8; /* 0xca8 */
    s16 unk_CAC; /* 0xcac */
    s16 unk_CAE; /* 0xcae */
    s16 unk_CB0; /* 0xcb0 */
    u16 unk_CB2; /* 0xcb2 */
    s16 unk_CB4; /* 0xcb4 */
    u8 pad_CB6[0x2];
    s32 unk_CB8; /* 0xcb8 */
    u8 pad_CBC[0xaf0];
    s32 unk_17AC; /* 0x17ac */
    u8 pad_17B0[0x6c];
    s16 unk_181C; /* 0x181c */
    u8 pad_181E[0x7db];
    s8 unk_1FF9; /* 0x1ff9 */
    s8 unk_1FFA; /* 0x1ffa */
    u8 pad_1FFB[0x2];
    s8 unk_1FFD; /* 0x1ffd */
    u8 pad_1FFE[0x5];
    s8 unk_2003; /* 0x2003 */
    s8 unk_2004; /* 0x2004 */
    u8 pad_2005[0xb];
    s8 unk_2010; /* 0x2010 */
    s8 unk_2011; /* 0x2011 */
    u8 pad_2012[0x2];
};
typedef char dbz_size_check_Obj_001B5630_a0[1 - 2 * (sizeof(Obj_001B5630_a0) != 0x2014)];


M2C_UNK add_character_status_property_value();
s32 is_phase_in_window_centered_at_180(s32, float);
M2C_UNK reset_character_animation_action_state();
void update_character_animation_heading(Obj_001B5630_a0 *, s32, float);

void FUN_001b5630(u8 *actor)
{
  Obj_001B5630_a0 *arg0 = (Obj_001B5630_a0 *)(void *)actor;
  f32 var_f12;
  arg0->unk_CAE = arg0->unk_CAC;
  arg0->unk_CAC = 0x24;
  if (arg0->unk_CAE == arg0->unk_CAC)
  {
    arg0->unk_CB0 += 1;
  }
  else
  {
    arg0->unk_CB0 = 0;
  }
  arg0->unk_CB2 = 0;
  if (arg0->unk_2010 != 0)
  {
    arg0->unk_CB2 |= 0x8000;
  }
  if (arg0->unk_2011 != 0)
  {
    arg0->unk_CB2 |= 0x4000;
  }
  arg0->unk_B70 = (arg0->unk_CB4 != 0) ? (0x28) : (0x2E);
  if (arg0->unk_1FF9 != 0)
  {
    arg0->unk_B70 += 0x100;
  }
  if (is_phase_in_window_centered_at_180(arg0->unk_17AC, 180.0f) != 0)
  {
    var_f12 = -1.0f;
  }
  else
  {
    var_f12 = 1.0f;
  }
  update_character_animation_heading(arg0, 0, var_f12);
  reset_character_animation_action_state(arg0);
  arg0->unk_CA4 = 0.1f;
  arg0->unk_CA8 = 0.1f;
  arg0->unk_CB8 = 0;
  arg0->unk_2003 = 0;
  arg0->unk_1FFD = 1;
  arg0->unk_181C = 0;
  arg0->unk_2004 = 0;
  FUN_001dd680(arg0, 0);
  if ((arg0->unk_CAE != 0x12) || (arg0->unk_1FFA != 1))
  {
    add_character_status_property_value(arg0, 0x12, 1);
  }
}
