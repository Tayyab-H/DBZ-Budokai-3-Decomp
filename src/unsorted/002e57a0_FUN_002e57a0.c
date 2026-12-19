#include "m2c_prelude.h"

M2C_UNK FUN_001f0830();
M2C_UNK FUN_0028df20();
M2C_UNK FUN_002e4d60();
M2C_UNK FUN_002e6770();
s64 FUN_002f4a80(s32);
M2C_UNK FUN_002f4a90();
M2C_UNK begin_fade_increment_and_set_ready();

typedef struct {
  u8 head[0x30];
  s8 *state;
} Owner;

void FUN_002e57a0(Owner *arg0)
{
  s8 *new_var = arg0->state;
  FUN_002e4d60(new_var);
  if ((s16)FUN_002f4a80(*(s32 *)(new_var + 0xC)) == 4)
  {
    FUN_002f4a90(*((s32 *) (new_var + 0xC)));
    *((s32 *) (new_var + 0xC)) = 0;
    if ((*(u16 *)(arg0->state + 0xD0)) & 0x80)
    {
      FUN_0028df20();
    }
    FUN_002e6770(arg0);
    FUN_001f0830(0x19, 0);
    begin_fade_increment_and_set_ready(0xA, 0);
  }
}


