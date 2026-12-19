#include "m2c_prelude.h"

M2C_UNK rebuild_background_render_tasks();
extern M2C_UNK (*D_004682E8)();
extern u8 *D_00470570;

s32 FUN_001b0660(void)
{
  u8 *new_var;
  new_var = D_00470570;
  if (D_00470570 == ((void *) 0))
  {
    return 0;
  }
  *((s16 *) (((s8 *) D_00470570) + 0x8948)) = -1;
  *((s16 *) (((s8 *) new_var) + 0x8944)) = 0;
  rebuild_background_render_tasks();
  (*(M2C_UNK (**)())0x004682E8)();
  return 0;
}

