#include "m2c_prelude.h"

M2C_UNK FUN_00308a10();
M2C_UNK FUN_00309d60();
M2C_UNK FUN_0030b0b0();
extern u8 D_005C4120[];

void dispatch_secondary_scene_runtime_mode(void)
{
  switch ((*D_005C4120))
  {
    case 0:
      FUN_00308a10((*D_005C4120));
      return;

    case 1:
      FUN_00309d60((*D_005C4120));
      return;
      return;

    case 2:
      FUN_0030b0b0((*D_005C4120));

  }

}

