#include "m2c_prelude.h"

M2C_UNK FUN_001f0820();
s32 FUN_002e3ed0();
extern void *D_00470950;
extern s8 D_00470954;
extern void FUN_002e9bf0();

void FUN_002e9ca0(void)
{
  void *new_var;
  void (*var_v1)(void);
  if ((FUN_002e3ed0() != 1) && (FUN_002e3ed0() != 2))
  {
    if (D_00470954 != 0)
    {
      var_v1 = &FUN_002e9bf0;
      new_var = D_00470950;
      if ((&FUN_002e9bf0) == ((void *) 0))
      {
        var_v1 = (void *) 0;
      }
      *((void (**)(void)) (((s8 *) new_var) + 0x1C)) = var_v1;
      return;
    }
    FUN_001f0820();
    *((M2C_UNK **) (((s8 *) D_00470950) + 0x1C)) = (void *) 0;
  }
}


