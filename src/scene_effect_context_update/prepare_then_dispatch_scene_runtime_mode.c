#include "m2c_prelude.h"

M2C_UNK FUN_00308980();
M2C_UNK FUN_00309cd0();
M2C_UNK FUN_0030b020();
M2C_UNK FUN_003105b0();
extern u8 D_005C4120[];

void prepare_then_dispatch_scene_runtime_mode(void)
{
  FUN_003105b0();
  switch ((*D_005C4120))
  {
    case 0:
      FUN_00308980((*D_005C4120));
      return;

    case 1:
      FUN_00309cd0((*D_005C4120));
      return;
      return;

    case 2:
      FUN_0030b020((*D_005C4120));

  }

}

