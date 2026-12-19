#include "m2c_prelude.h"

M2C_UNK FUN_002eac30();
M2C_UNK dispatch_character_state_action();
typedef struct SceneActionRow {
  u8 header[8];
  s16 actions[];
} SceneActionRow;
typedef struct CharacterActionState {
  u8 before_action[0x13A0];
  s32 action;
  u8 remaining[0x2020 - 0x13A4];
} CharacterActionState;
extern CharacterActionState *D_00470570;
extern u8 *D_00470958;

void FUN_002eaf70(s32 arg0)
{
  unsigned char new_var2;
  s32 (*temp_v1)();
  s32 temp_v1_3;
  s32 var_a0;
  s8 *new_var3;
  int temp_a2;
  s8 *new_var;
  s8 *temp_s0;
  u8 *temp_s1;
  u8 *temp_v0;
  u8 *temp_v1_2;
  temp_s0 = D_00470958;
  new_var = (s8 *) temp_s0;
  if ((*((s32 *) (new_var + 0x18))) == 0)
  {
    var_a0 = 1;
  }
  else
  {
    temp_v1 = *((s32 (**)()) (((s8 *) temp_s0) + 0x24));
    if (temp_v1 != ((void *) 0))
    {
      var_a0 = temp_v1();
    }
    else
    {
      if ((*((s32 *) (((s8 *) temp_s0) + 0xC))) == 1)
      {
        var_a0 = 1;
      }
      else
      {
        var_a0 = 0;
      }
    }
  }
  ;
  if ((var_a0 != 0) && ((var_a0 != 1) || (arg0 != 0)))
  {
    temp_v1_2 = *((u8 **) (new_var + 0x18));
    if (((*((s8 *) (((s8 *) temp_v1_2) + 0))) & 2) && ((*((s8 *) (((s8 *) temp_v1_2) + 3))) < 0))
    {
      SceneActionRow *actions;
      CharacterActionState *character;
      temp_a2 = *(s8 *)(temp_v1_2 + 1);
      actions = *(SceneActionRow **)(new_var + 0x14);
      var_a0 = actions->actions[temp_a2];
      character = &D_00470570[temp_a2];
      temp_s1 = (u8 *)character + 0x830;
      new_var3 = (s8 *)temp_s1;
      temp_v1_3 = var_a0 + 0x2D8;
      if (character->action != temp_v1_3)
      {
        *((s16 *) (new_var3 + 0xCB4)) = 1;
        *((s32 *) (new_var3 + 0xB70)) = temp_v1_3;
        *((s16 *) (new_var3 + 0xCB6)) = 1;
        dispatch_character_state_action(temp_s1, 0xF, temp_a2);
        *((s32 *) (new_var3 + 0xCA4)) = 0x3DCCCCCD;
        *((s32 *) (new_var3 + 0xCA8)) = 0x3D4CCCCD;
      }
    }
    *((s32 *) (((s8 *) temp_s0) + 0x20)) = (s32) ((*((s32 *) (((s8 *) temp_s0) + 0x20))) + 1);
    if ((*((s8 *) (((s8 *) (*((u8 **) (new_var + 0x18)))) + 0))) & 1)
    {
      *((s32 *) (new_var + 0x48)) = (*((s32 *) (((s8 *) temp_s0) + 0x48))) + 1;
    }
    FUN_002eac30();
  }
}





