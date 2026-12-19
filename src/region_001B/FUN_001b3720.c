#include "m2c_prelude.h"
typedef struct Obj_001B3720_a0 Obj_001B3720_a0;

/* 0x2014 bytes; used by 1 functions; e.g. arg:001B3720:arg0 */
struct Obj_001B3720_a0 {
    u8 pad_0[0xb70];
    s32 unk_B70; /* 0xb70 */
    u8 pad_B74[0x30];
    s32 unk_BA4; /* 0xba4 */
    u8 pad_BA8[0xf8];
    s32 unk_CA0; /* 0xca0 */
    s32 unk_CA4; /* 0xca4 */
    s32 unk_CA8; /* 0xca8 */
    s16 unk_CAC; /* 0xcac */
    s16 unk_CAE; /* 0xcae */
    s16 unk_CB0; /* 0xcb0 */
    u16 unk_CB2; /* 0xcb2 */
    s16 unk_CB4; /* 0xcb4 */
    u8 pad_CB6[0x2];
    s32 unk_CB8; /* 0xcb8 */
    u8 pad_CBC[0xb28];
    f32 unk_17E4; /* 0x17e4 */
    f32 unk_17E8; /* 0x17e8 */
    u8 pad_17EC[0x30];
    s16 unk_181C; /* 0x181c */
    u8 pad_181E[0x8a];
    f32 unk_18A8; /* 0x18a8 */
    u8 pad_18AC[0x74d];
    s8 unk_1FF9; /* 0x1ff9 */
    u8 pad_1FFA[0x3];
    s8 unk_1FFD; /* 0x1ffd */
    u8 pad_1FFE[0x5];
    s8 unk_2003; /* 0x2003 */
    u8 pad_2004[0xb];
    s8 unk_200F; /* 0x200f */
    s8 unk_2010; /* 0x2010 */
    s8 unk_2011; /* 0x2011 */
    u8 pad_2012[0x2];
};
typedef char dbz_size_check_Obj_001B3720_a0[1 - 2 * (sizeof(Obj_001B3720_a0) != 0x2014)];


/* Warning: missing "jr $ra" in last block of FUN_001b3720 (.L001B3930). */

s32 lookup_character_animation_transition_rule();
M2C_UNK reset_character_animation_action_state();
M2C_UNK reset_character_animation_event_state();
M2C_UNK update_character_meta_control_target();
M2C_UNK FUN_001d7cc0();
M2C_UNK FUN_001abd30();

void FUN_001b3720(Obj_001B3720_a0 *arg0)
{
  s16 temp_v0;
  arg0->unk_CAE = arg0->unk_CAC;
  arg0->unk_CAC = 0x2B;
  if (arg0->unk_CAE == arg0->unk_CAC)
  {
    arg0->unk_CB0 += 1;
  }
  else
  {
    arg0->unk_CB0 = 0;
  }
  temp_v0 = arg0->unk_CAC;
  switch (temp_v0)
  {
    case 0:
      arg0->unk_CB2 = 1;
      break;

    case 1:
      arg0->unk_CB2 = 2;
      break;

    case 4:
      arg0->unk_CB2 = 4;
      break;

    case 5:
      arg0->unk_CB2 = 8;
      break;

    case 6:
      arg0->unk_CB2 = 0x10;
      break;

    case 7:

    case 8:
      arg0->unk_CB2 = 0x20;
      break;

    case 9:
      arg0->unk_CB2 = 0x40;
      break;

    case 11:
      arg0->unk_CB2 = 0x80;
      break;

    default:
      arg0->unk_CB2 = 0;
      break;

  }

  if (arg0->unk_2010 != 0)
  {
    arg0->unk_CB2 |= 0x8000;
  }
  if (arg0->unk_2011 != 0)
  {
    arg0->unk_CB2 |= 0x4000;
  }
  arg0->unk_B70 = 0x3A;
  if (arg0->unk_1FF9 != 0)
  {
    arg0->unk_B70 += 0x100;
  }
  reset_character_animation_action_state(arg0);
  arg0->unk_CA4 = 0;
  arg0->unk_CA8 = 0x3DCCCCCD;
  arg0->unk_CB8 = 0;
  arg0->unk_2003 = 1;
  arg0->unk_1FFD = 1;
  arg0->unk_181C = 0;
  arg0->unk_CA0 = 0;
  arg0->unk_CB4 = 0;
  arg0->unk_18A8 = 120.0f + (120.0f * (arg0->unk_17E4 / arg0->unk_17E8));
  if (arg0->unk_2010 != 0)
  {
    arg0->unk_18A8 += 60.0f;
  }
  if (lookup_character_animation_transition_rule(arg0, arg0->unk_BA4) != 0)
  {
    arg0->unk_18A8 += 60.0f;
  }
  reset_character_animation_event_state(arg0, 0);
  if (arg0->unk_200F > 0)
  {
    arg0->unk_200F = 2;
  }
  update_character_meta_control_target(arg0);
  FUN_001d7cc0(arg0, 3);
  FUN_001abd30((u8 *)arg0 + 0x1360);
}

