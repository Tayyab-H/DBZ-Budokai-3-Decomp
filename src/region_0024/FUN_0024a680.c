#include "m2c_prelude.h"

M2C_UNK FUN_00209c50();
M2C_UNK FUN_00209d20();
s32 FUN_0020ad30();
s32 FUN_0020ae80();
s32 FUN_0020b020();
M2C_UNK dispatch_descriptor_record_phase_callbacks();
M2C_UNK set_descriptor_context_pointer();
M2C_UNK set_resource_translation_context();

void FUN_0024a680(void *arg0)
{
  s8 *new_var4;
  s32 temp_s1;
  s8 *new_var3[2];
  s16 temp_v1;
  s32 temp_s0;
  s8 *new_var;
  s8 *new_var6;
  volatile s32 *new_var5;
  s32 temp_v0;
  s32 new_var2;
  new_var3[1] = *((void **) (((s8 *) arg0) + 0xC));
  new_var4 = (s8 *) new_var3[1];
  temp_s1 = *((s32 *) (((s8 *) (*((void **) (((s8 *) arg0) + 8)))) + 0x1350));
  temp_s0 = FUN_0020b020(temp_s1, *((s16 *) (new_var4 + 0x20)), *((s16 *) (((s8 *) new_var3[1]) + 0x22)));
  new_var = new_var4;
  set_resource_translation_context(temp_s0, FUN_0020ad30(temp_s1, *((s16 *) (new_var + 0x20)), *((s16 *) (new_var + 0x22))));
  temp_v1 = *((s16 *) (new_var + 0x60));
  if (temp_v1 != 0)
  {
    temp_v0 = FUN_0020ae80(temp_s1, *((s16 *) (new_var + 0x5A)), (s16) (temp_v1 + 0));
    if (temp_v0 != 0)
    {
      set_descriptor_context_pointer(temp_v0);
    }
  }
  new_var6 = (s8 *) arg0;
  temp_s1 = *((s32 *) (new_var6 + 0x44));
  if (temp_s1 != 0)
  {
    FUN_00209d20(0);
    dispatch_descriptor_record_phase_callbacks(*((s32 *) (new_var6 + 0x44)));
    FUN_00209c50();
  }
}





