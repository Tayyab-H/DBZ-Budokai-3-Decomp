#include "m2c_prelude.h"

u8 * register_tcb();
extern M2C_UNK D_001CAFE0[];
extern M2C_UNK D_001CB020[];
extern s32 D_00470570;
extern const char D_004692B0[];

s32 FUN_001cc710(u8 **arg0, u8 *arg1)
{
  s32 temp_s0;
  int new_var;
  u8 *temp_s2;
  u8 *temp_t0;
  u8 *temp_v0;
  s32 temp_s1;
  u8 *temp_v1;
  temp_v1 = *((u8 **) (((s8 *) arg1) + 0x2C));
  temp_t0 = *arg0;
  temp_s1 = *((s32 *) (((s8 *) temp_v1) + 0));
  new_var = (*((s32 *) (((s8 *) temp_v1) + 8))) * 4;
  temp_s0 = *((s32 *) (((s8 *) temp_v1) + 4));
  temp_s2 = *((u8 **) (((s8 *) (new_var + D_00470570)) + 0x8934));
  temp_v0 = register_tcb(&(*D_001CB020), 0, *((s32 *) (((s8 *) temp_t0) + 0x10)), *((s32 *) (((s8 *) temp_t0) + 0x14)), *((s32 *) (((s8 *) temp_t0) + 0x18)), D_004692B0);
  *((s32 *) (((s8 *) temp_v0) + 0x30)) = 0;
  *((f32 *) (((s8 *) temp_v0) + 0x34)) = (f32) temp_s1;
  *((M2C_UNK **) (((s8 *) temp_v0) + 0x38)) = &(*D_001CAFE0);
  *((s32 *) (((s8 *) temp_v0) + 0x3C)) = (s32) ((*((s32 *) (((s8 *) temp_s2) + 0x1350))) + 2);
  *((s32 *) (((s8 *) temp_v0) + 0x40)) = temp_s0;
  return 1;
}



