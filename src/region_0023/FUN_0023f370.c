#include "m2c_prelude.h"

s32 FUN_0021c280();
M2C_UNK FUN_0023b4c0();
M2C_UNK FUN_0023b6b0();
extern void *D_00470570;

void FUN_0023f370(void)
{
  unsigned long new_var;
  s32 var_s0;
  if (FUN_0021c280(0x200000) != 0)
  {
    var_s0 = 0;
    if (0 < (*((s32 *) (((s8 *) D_00470570) + 0x88D8))))
    {
      do
      {
        FUN_0023b6b0(var_s0);
        var_s0 += 1;
      }
      while (var_s0 < (*((s32 *) (((s8 *) D_00470570) + (0x88D8 & 0xFFFFFFFFFFFFFFFFu)))));
    }
    FUN_0023b4c0();
  }
}

