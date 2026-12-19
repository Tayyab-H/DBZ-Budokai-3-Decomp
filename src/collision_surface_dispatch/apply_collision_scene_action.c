#include "m2c_prelude.h"

M2C_UNK FUN_001f3ec0();
M2C_UNK FUN_00209280();
M2C_UNK FUN_00209450();
M2C_UNK FUN_002cf6e0();
extern M2C_UNK D_0051CCE0[];
extern M2C_UNK D_0051CD46[];

void apply_collision_scene_action(s32 arg0, s32 arg1)
{
  s32 var_s1;
  switch (arg1)
  {
    case 9:
      if (arg0 < 0)
    {
      s8 *var_s0;
      FUN_00209280(0x02000008, 0);
      var_s1 = 0;
      var_s0 = &(*D_0051CCE0);
      do
      {
        *((s16 *) (((s8 *) var_s0) + 0x66)) = 0;
        FUN_002cf6e0(var_s1, 9);
        var_s1 += 1;
        var_s0 += 0x10;
      }
      while (var_s1 < 4);
      return;
    }
      FUN_00209280((1 << arg0) | 0x02000008, 1);
      *((s16 *) (((s8 *) &(*D_0051CD46)) + (arg0 * 0x10))) = 0;
      FUN_002cf6e0(arg0, 9);
      return;

    case 13:
      FUN_001f3ec0();
      return;

    default:
      FUN_00209450(0x02000001, 1);
      FUN_00209450(0x02000002, 1);
      FUN_00209450(0x02000008, 1);
      FUN_001f3ec0();
      return;

  }

}

