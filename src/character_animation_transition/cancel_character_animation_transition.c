#include "m2c_prelude.h"

M2C_UNK FUN_00144430();
M2C_UNK FUN_002470b0();

void cancel_character_animation_transition(u8 *arg0)
{
  union {
    s64 v;
    struct {
      s32 lo;
      s32 hi;
    } s;
  } pk;
  u8 *temp_s0;
  pk.s.lo = (s32) arg0;
  pk.s.hi = 7;
  FUN_002470b0(-1, pk.v);
  *((s32 *) (((s8 *) arg0) + 0x1860)) = 0xBF800000;
  temp_s0 = arg0 + 0x1AA0;
  if ((*((s32 *) (((s8 *) arg0) + 0x1AA4))) > 0)
  {
    FUN_00144430(temp_s0);
    *((s32 *) (((s8 *) temp_s0) + 4)) = 0;
  }
  *((s32 *) (((s8 *) arg0) + 0x1CF0)) = -1;
}

