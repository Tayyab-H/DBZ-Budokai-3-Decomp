#include "m2c_prelude.h"

M2C_UNK advance_character_frame_state_with_unit_scale();
M2C_UNK record_character_animation_status_event();
extern M2C_UNK (*D_00468510[])(void *);

void FUN_001b3660(void *arg0)
{
  s8 *new_var2;
  s8 *new_var;
  advance_character_frame_state_with_unit_scale(arg0, 0);
  new_var2 = (s8 *) arg0;
  if ((*((f32 *) (((s8 *) arg0) + 0x18A8))) <= 0.0f)
  {
    *((s32 *) (new_var2 + 0x1864)) = 1;
    new_var = (s8 *) arg0;
    if (((*((s8 *) (new_var + 0x1FF9))) != 0) && ((((*((f32 *) (new_var + 0x44))) - (*((f32 *) (((s8 *) (*((void **) (((s8 *) arg0) + 0xBB4)))) + 0xC)))) - (*((f32 *) (((s8 *) arg0) + 0x1844)))) <= 0.0f))
    {
      *((s8 *) (((s8 *) arg0) + 0x1FF9)) = 0;
      *((s32 *) (((s8 *) arg0) + 0x1864)) = (s32) ((*((s32 *) (((s8 *) arg0) + 0x1864))) | 8);
    }
    *((s8 *) (((s8 *) arg0) + 0x2004)) = 1;
    *((s8 *) (((s8 *) arg0) + 0x1FFB)) = 1;
    *((s16 *) (((s8 *) arg0) + 0xCB6)) = 0;
    *((s8 *) (((s8 *) arg0) + 0x2006)) = 0;
    D_00468510[0](arg0);
    record_character_animation_status_event(1, arg0);
  }
}

