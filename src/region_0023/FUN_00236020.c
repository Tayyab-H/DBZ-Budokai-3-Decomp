#include "m2c_prelude.h"

s32 FUN_002300e0(u8 *arg0);
s32 advance_character_resource_action_script(u8 *arg0);
extern s32 D_00470570;
typedef struct { u8 pad[0x42]; s8 v; u8 pad2[0xC0 - 0x43]; } E;
extern E D_0058BBB0[];

s32 FUN_00236020(u8 *arg0)
{
  s32 idx = *((s32 *) ((D_00470570 + (((s8) arg0[6]) * 0x2020)) + 0x1B80));
  s8 *new_var;
  new_var = &D_0058BBB0[idx].v;
  if ((*new_var) <= (-1))
  {
    return FUN_002300e0(arg0);
  }
  else
  {
    return advance_character_resource_action_script(arg0);
  }
}

