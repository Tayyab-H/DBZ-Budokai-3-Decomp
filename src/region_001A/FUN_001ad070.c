#include "m2c_prelude.h"

M2C_UNK FUN_001ac490();
M2C_UNK begin_fade_increment_with_callbacks();
M2C_UNK set_character_resource_pool_mode_flags();
extern void *D_00470570;
extern u8 D_005116E0[];
extern void FUN_001b04a0();

void FUN_001ad070(void)
{
  s8 *new_var;
  new_var = (s8 *) D_00470570;
  *((s32 *) (new_var + 0x88F8)) = 8;
  *((s32 *) (new_var + 0x890C)) = 0;
  *((s32 *) (new_var + 0x8910)) = 0;
  set_character_resource_pool_mode_flags(-1, 1);
  FUN_001ac490(&D_005116E0);
  begin_fade_increment_with_callbacks(-1, &FUN_001b04a0, 0);
}

