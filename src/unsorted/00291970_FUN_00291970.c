#include "m2c_prelude.h"

M2C_UNK FUN_002bd660();
extern void *D_005AA5A0[];
extern void advance_hyper_control_scene_setup();

void FUN_00291970(void)
{
  s8 *new_var2;
  void (*var_v1)();
  void *new_var;
  FUN_002bd660(0xB000, 0x80000);
  var_v1 = &advance_hyper_control_scene_setup;
  new_var = D_005AA5A0[0];
  new_var2 = (s8 *) new_var;
  if ((&advance_hyper_control_scene_setup) == ((void *) 0))
  {
    var_v1 = (void *) 0;
  }
  *((void (**)()) (new_var2 + 0x1C)) = var_v1;
}



