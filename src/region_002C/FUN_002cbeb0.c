#include "m2c_prelude.h"

M2C_UNK FUN_00226030();
M2C_UNK FUN_002e9ba0();
M2C_UNK FUN_002eb3e0();
M2C_UNK start_character_hyper_control();
extern void *D_00470570;
extern void *D_0047091C;

void FUN_002cbeb0(void)
{
  s32 sp20[4];
  s8 *new_var;
  int new_var2;
  void *temp_s0;
  void *temp_v1;
  temp_s0 = D_0047091C;
  *((s8 *) (((s8 *) D_00470570) + 0x8AAD)) = 1;
  if ((*((s32 *) (((s8 *) temp_s0) + 0xC))) != 0x1E)
  {
    if ((new_var2 = temp_v1 && temp_v1) && temp_v1)
    {
    }
  }
  else
  {
    start_character_hyper_control(*((s32 *) (((s8 *) temp_s0) + 0)), 1);
  }
  temp_v1 = *((void **) (((s8 *) temp_s0) + 0));
  *((s16 *) (((s8 *) temp_v1) + 0x13A4)) = (s16) (*((s16 *) (((s8 *) (*((void **) (((s8 *) temp_v1) + 0x1CF4)))) + 0x1A)));
  FUN_002eb3e0(*((s32 *) (((s8 *) temp_s0) + 4)), (*((s32 *) ((new_var = (s8 *) temp_s0) + 0xC))) - (*((s32 *) (((s8 *) temp_s0) + 0x10))));
  sp20[0] = 0;
  FUN_00226030(0x27, sp20);
  FUN_002e9ba0(0);
}


