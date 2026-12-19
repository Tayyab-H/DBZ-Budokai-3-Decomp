#include "m2c_prelude.h"

M2C_UNK FUN_001f3d80();
M2C_UNK FUN_001f3df0();
M2C_UNK dispatch_descriptor_record_phase_callbacks();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;

void FUN_002cdd50(void *arg0)
{
  s32 *p = (s32 *) (((s8 *) arg0) + 0x30);
  D_00470238 = 0;
  set_resource_translation_context(p[1], 0x02003000);
  FUN_001f3df0(arg0);
  dispatch_descriptor_record_phase_callbacks(p[2]);
  FUN_001f3d80(arg0);
}
