#include "m2c_prelude.h"
#include "character_completion_state.h"
#include "character_animation_state.h"
typedef struct CharacterCompletionState CharacterCompletionState;

/* 0x2014 bytes; used by 2 functions; e.g. arg:001D9480:arg0, arg:001D92B0:arg0>0x1354 */
struct CharacterCompletionState {
    u8 pad_0[0xba4];
    s32 unk_BA4; /* 0xba4 */
    s32 unk_BA8; /* 0xba8 */
    u8 pad_BAC[0x7a4];
    s32 unk_1350; /* 0x1350 */
    s32 unk_1354; /* 0x1354 */
    u8 pad_1358[0x468];
    f32 unk_17C0; /* 0x17c0 */
    u8 pad_17C4[0x1c];
    s32 unk_17E0; /* 0x17e0 */
    u8 pad_17E4[0xb0];
    s32 unk_1894; /* 0x1894 */
    s32 unk_1898; /* 0x1898 */
    u8 pad_189C[0x1ac];
    s32 unk_1A48; /* 0x1a48 */
    u8 pad_1A4C[0x74];
    s32 unk_1AC0; /* 0x1ac0 */
    s32 unk_1AC4; /* 0x1ac4 */
    u8 pad_1AC8[0x22c];
    s8 * unk_1CF4; /* 0x1cf4 */
    u8 pad_1CF8[0x1f0];
    s32 unk_1EE8; /* 0x1ee8 */
    u8 pad_1EEC[0xed];
    s8 unk_1FD9; /* 0x1fd9 */
    s8 unk_1FDA; /* 0x1fda */
    u8 pad_1FDB[0x9];
    s8 unk_1FE4; /* 0x1fe4 */
    u8 pad_1FE5[0x13];
    s8 unk_1FF8; /* 0x1ff8 */
    u8 pad_1FF9[0x16];
    s8 unk_200F; /* 0x200f */
    s8 unk_2010; /* 0x2010 */
    u8 pad_2011[0x3];
};
typedef char dbz_size_check_CharacterCompletionState[1 - 2 * (sizeof(CharacterCompletionState) != 0x2014)];


M2C_UNK FUN_001d7cc0();
M2C_UNK FUN_00226030();
M2C_UNK FUN_00243de0();
s32 func_1D9480();
M2C_UNK register_character_meta_control_transition();

extern u8 *D_00470570;

s32 update_character_completion_state(void *character_state)
{
  CharacterCompletionState *arg0 = character_state;
  struct
  {
    s32 pad[4];
    s32 a;
    s32 b;
    s32 pad2[6];
  } sp40;
  struct
  {
    s32 a;
    s32 b;
    s32 pad2[2];
  } sp30;
  s16 temp_v1;
  s32 new_var;
  s32 temp_a2;
  s32 temp_v0;
  s32 temp_v0_2;
  s32 var_v0;
  u8 *temp_s0;
  temp_s0 = D_00470570;
  if (arg0->unk_1FF8 != (-1))
  {
    arg0->unk_1898 = -1;
    return arg0->unk_1898;
  }
  temp_v0 = arg0->unk_1898;
  if (temp_v0 >= 0)
  {
    return temp_v0;
  }
  if ((*((s16 *) (((s8 *) temp_s0) + 0x8944))) == 0)
  {
    temp_v0_2 = select_character_meta_control_target_index(character_state);
    if ((arg0->unk_BA4 != temp_v0_2) && (arg0->unk_BA8 != temp_v0_2))
    {
      if (arg0->unk_200F == 2)
      {
        arg0->unk_1A48 = -1;
        arg0->unk_200F = 0;
      }
      register_character_meta_control_transition(&arg0->pad_0[0x650], temp_v0_2);
    }
  }
  arg0->unk_2010 = 0;
  sp30.a = arg0->unk_1350;
  sp30.b = arg0->unk_2010;
  FUN_00226030(0x35, &sp30);
  arg0->unk_17E0 = 0xBF800000;
  if ((*((s16 *) (((s8 *) D_00470570) + 0x8944))) == 0)
  {
    sp40.a = arg0->unk_1350;
    sp40.b = 2;
    FUN_00243de0(2, &sp40);
  }
  arg0->unk_1898 = 0;
  var_v0 = *((s8 *) (((s8 *) temp_s0) + 0x8AB1));
  if (var_v0 != 0)
  {
    var_v0 = 1 - (((var_v0 < 0) ? -var_v0 : var_v0) - 1);
    if (var_v0 == arg0->unk_1350)
    {
      arg0->unk_1AC4 = 0;
      return arg0->unk_1898;
    }
  }
  if (arg0->unk_1FE4 == 0)
  {
    if ((!(arg0->unk_17C0 <= 0.0f)) && (arg0->unk_1FDA > 0))
    {
      temp_a2 = arg0->unk_1EE8;
      arg0->unk_1AC0 = temp_a2;
      arg0->unk_1AC4 = 0x20;
      arg0->unk_1FE4 = 1;
      arg0->unk_1898 = 2;
      FUN_001d7cc0(arg0, 1, temp_a2);
    }
    if (arg0->unk_1FD9 > 0)
    {
      arg0->unk_1AC0 = arg0->unk_1EE8;
      arg0->unk_1AC4 = 0x1F;
      arg0->unk_1FE4 = 1;
      arg0->unk_1898 = 2;
    }
  }

  arg0->unk_1894 += 1;
  temp_v1 = *((s16 *) (((s8 *) arg0->unk_1CF4) + 0x1E));
  if (temp_v1 >= 0)
  {
    if (arg0->unk_1894 < temp_v1)
    {
      goto block_27;
    }
  }
  else
  {
    block_27:
    arg0->unk_1AC0 = arg0->unk_1EE8;

    arg0->unk_1AC4 = 0x1E;
    arg0->unk_1898 = 2;
  }
  if ((arg0->unk_1898 == 2) && (func_1D9480(arg0->unk_1354) == 0))
  {
    arg0->unk_1AC0 = 0;
    arg0->unk_1AC4 = 0;
    arg0->unk_1898 = 1;
  }
  return arg0->unk_1898;
}



