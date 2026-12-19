#include "m2c_prelude.h"

M2C_UNK stop_character_script_input_task();
extern s32 D_00470570;

s32 FUN_001cba50(void *arg0, void *arg1)
{
  int new_var;
  new_var = (*(*((s32 **) (((s8 *) arg1) + 0x2C)))) * 4;
  stop_character_script_input_task(*((s32 *) (((s8 *) (new_var + D_00470570)) + 0x8934)));
  return 1;
}

