#include "m2c_prelude.h"

extern s32 D_0047066C;
extern M2C_UNK D_00526440[];

s32 FUN_00201b20(u8 *arg0)
{
  s32 temp_a1;
  u8 *var_a3;
  u8 *new_var2;
  s8 *new_var;
  new_var = (s8 *) arg0;
  var_a3 = *((u8 **) (new_var + 0x3C));
  new_var2 = arg0 + 0x44;
  goto test;
  loop:
  {
    temp_a1 = (int) (var_a3 + 0x40);
    {
      u8 *vu_ptr0 = (u8 *) (var_a3 + 0x50);
      /* VU0 macro code */
asm {
lqc2 vf1, 0(temp_a1)
lqc2 vf2, 0(vu_ptr0)
vadd.xyzw vf1, vf1, vf2
sqc2 vf1, 0(temp_a1)
}
    }
    if ((*((f32 *) (((s8 *) var_a3) + 0x4C))) <= 0.0f)
    {
      *(*((u8 ***) (((s8 *) var_a3) + 4))) = *((u8 **) (((s8 *) var_a3) + 0));
      *((u8 ***) (((s8 *) (*((u8 **) (((s8 *) var_a3) + 0)))) + 4)) = (u8 **) (*((u8 ***) (((s8 *) var_a3) + 4)));
      *((s32 *) (new_var + 0x4C)) = (s32) ((*((s32 *) (new_var + 0x4C))) - 1);
      *((&(*D_00526440)) + (D_0047066C * 1)) = (int) var_a3;
      D_0047066C += 1;
      if (D_0047066C >= 0x800)
      {
        D_0047066C = 0;
      }
    }
    var_a3 = *((u8 **) (((s8 *) var_a3) + 0));
  }

  test:
  if (var_a3 != new_var2)
  {
    goto loop;
  }

  return 0;
}



