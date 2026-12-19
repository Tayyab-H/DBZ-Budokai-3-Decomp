#include "m2c_prelude.h"

M2C_UNK FUN_001f3d80();
M2C_UNK FUN_001f3df0();
M2C_UNK dispatch_descriptor_record_phase_callbacks();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;

void FUN_002cda30(void *arg0)
{
  u8 *p = ((u8 *) arg0) + 0x30;
  D_00470238 = 0;
  if ((!arg0) && (!arg0))
  {
  }
  set_resource_translation_context(*((s32 *) (((s8 *) arg0) + 0x34)), 0x02003000);
  FUN_001f3df0(arg0);
  dispatch_descriptor_record_phase_callbacks(*((s32 *) (p + 8)));
  FUN_001f3d80(arg0);
}



