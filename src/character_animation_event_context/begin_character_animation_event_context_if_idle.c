#include "m2c_prelude.h"

extern void *D_00470570;

void begin_character_animation_event_context_if_idle(void *arg0, s32 arg1)
{
  s8 *new_var;
  s32 new_var2;
  new_var = (s8 *) D_00470570;
  if ((*((s8 *) (((s8 *) D_00470570) + (0x8AB2 & 0xFFFFu)))) <= 0)
  {
    *((s8 *) (new_var + 0x8AAD)) = 1;
    *((s8 *) (new_var + 0x8AB2)) = 1;
    *((s8 *) (new_var + 0x8AB3)) = (s8) (new_var2 = *((s32 *) (((s8 *) (*((void **) (((s8 *) arg0) + 0x1354)))) + 0x1350)));
    *((s32 *) (new_var + 0x891C)) = 0;
    *((s32 *) (((s8 *) (*((void **) (((s8 *) arg0) + 0x1354)))) + 0xC9C)) = 0;
    *((s32 *) (new_var + 0x8928)) = arg1;
  }
}

