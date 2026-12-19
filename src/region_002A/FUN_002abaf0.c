#include "m2c_prelude.h"

s32 audio_routes_all_report_state_3();
M2C_UNK set_audio_route_state();
extern void FUN_002aba70();

s32 FUN_002abaf0(void *arg0, void *arg1)
{
  s32 *temp_s0;
  s8 *new_var;
  *((void (**)()) (((s8 *) arg0) + 0x10)) = &FUN_002aba70;
  temp_s0 = *((s32 **) (((s8 *) arg1) + 0x2C));
  if ((*((s32 *) (((s8 *) (*((void **) (((s8 *) arg0) + 0)))) + 0xC))) == 3)
  {
    return 3;
    *((M2C_UNK **) ((new_var = (s8 *) arg0) + 0x10)) = (void *) 0;
  }
  if (audio_routes_all_report_state_3(*temp_s0) == 0)
  {
    return 3;
  }
  set_audio_route_state(*temp_s0, 0);
  *((M2C_UNK **) ((new_var = (s8 *) arg0) + 0x10)) = (void *) 0;
  return 1;
}


