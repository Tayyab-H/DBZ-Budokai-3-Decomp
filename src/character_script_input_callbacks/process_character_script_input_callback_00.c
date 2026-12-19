#include "m2c_prelude.h"
typedef struct CharacterScriptInput4 CharacterScriptInput4;
typedef struct QueryCharacterScript4 QueryCharacterScript4;

/* 0xc bytes; used by 1 functions; e.g. arg:001D5330:arg0 */
struct CharacterScriptInput4 {
    QueryCharacterScript4 * unk_0; /* 0x0 */
    u8 pad_4[0x4];
    s32 unk_8; /* 0x8 */
};
typedef char dbz_size_check_CharacterScriptInput4[1 - 2 * (sizeof(CharacterScriptInput4) != 0xc)];

/* 0x1ad6 bytes; used by 2 functions; e.g. arg:001E8AF0:arg0, arg:001D5330:arg0>0x0 */
struct QueryCharacterScript4 {
    u8 pad_0[0x13a4];
    s16 unk_13A4; /* 0x13a4 */
    u8 pad_13A6[0x728];
    s16 unk_1ACE; /* 0x1ace */
    s16 unk_1AD0; /* 0x1ad0 */
    s16 unk_1AD2; /* 0x1ad2 */
    s16 unk_1AD4; /* 0x1ad4 */
};
typedef char dbz_size_check_QueryCharacterScript4[1 - 2 * (sizeof(QueryCharacterScript4) != 0x1ad6)];


s64 query_character_script_input_mask();
s16 query_character_script_input_roll();

s32 process_character_script_input_callback_00(CharacterScriptInput4 *arg0)
{
  QueryCharacterScript4 *temp_s0;
  short temp_v1;
  s16 var_v0;
  temp_s0 = arg0->unk_0;
  if (temp_s0->unk_13A4 > (0 - 1))
  {
    temp_v1 = (s32) query_character_script_input_mask(&temp_s0->pad_0[0x1360], 0xF);
    if (temp_v1 == 0)
    {
      return 0;
    }
    var_v0 = (temp_v1 == arg0->unk_8) ? 1 : -1;
    temp_s0->unk_1ACE = var_v0;
    return 1;
  }
  temp_s0->unk_1ACE = query_character_script_input_roll(temp_s0);
  return temp_s0->unk_1ACE != 0;
}


