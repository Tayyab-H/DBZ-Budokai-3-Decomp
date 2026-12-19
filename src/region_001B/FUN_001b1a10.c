#include "m2c_prelude.h"
typedef struct Obj_001B1A10_a0 Obj_001B1A10_a0;

/* 0x2014 bytes; used by 1 functions; e.g. arg:001B1A10:arg0 */
struct Obj_001B1A10_a0 {
    u8 pad_0[0xb70];
    s32 unk_B70; /* 0xb70 */
    u8 pad_B74[0x130];
    s32 unk_CA4; /* 0xca4 */
    s32 unk_CA8; /* 0xca8 */
    s16 unk_CAC; /* 0xcac */
    s16 unk_CAE; /* 0xcae */
    s16 unk_CB0; /* 0xcb0 */
    u16 unk_CB2; /* 0xcb2 */
    u8 pad_CB4[0x4];
    s32 unk_CB8; /* 0xcb8 */
    u8 pad_CBC[0x133d];
    s8 unk_1FF9; /* 0x1ff9 */
    u8 pad_1FFA[0x3];
    s8 unk_1FFD; /* 0x1ffd */
    u8 pad_1FFE[0x5];
    s8 unk_2003; /* 0x2003 */
    u8 pad_2004[0xc];
    s8 unk_2010; /* 0x2010 */
    s8 unk_2011; /* 0x2011 */
    u8 pad_2012[0x2];
};
typedef char dbz_size_check_Obj_001B1A10_a0[1 - 2 * (sizeof(Obj_001B1A10_a0) != 0x2014)];


/* Warning: missing "jr $ra" in last block of FUN_001b1a10 (.L001B1B58). */

M2C_UNK reset_character_animation_action_state();
void update_character_meta_control_target(void *a);
s32 FUN_001abd30(void *a);

s32 FUN_001b1a10(Obj_001B1A10_a0 *arg0)
{
  s16 temp_v0;
  arg0->unk_CAE = arg0->unk_CAC;
  arg0->unk_CAC = 0x33;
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
  arg0->unk_B70 = 0x19;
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
  *(s16 *)((u8 *)arg0 + 0x181C) = 0;
  *(s8 *)((u8 *)arg0 + 0x200F) = 2;
  update_character_meta_control_target(arg0);
  return FUN_001abd30((u8 *)arg0 + 0x1360);
}

