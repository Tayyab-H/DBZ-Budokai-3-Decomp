#include "m2c_prelude.h"

extern f32 D_0046FD78;
extern M2C_UNK D_0047E540[];

void store_render_scalar_scaled_by_255(f32 fparg0)
{
  s64 temp_a0;
  M2C_UNK *new_var2;
  int new_var3;
  s64 temp_v1;
  s8 *new_var;
  new_var3 = ((u32) (new_var2 = &(*D_0047E540))) | 0x20000000;
  temp_a0 = new_var3;
  D_0046FD78 = fparg0;
  new_var = (s8 *) new_var3;
  temp_v1 = ((s64) (((temp_a0 = ((s32) (255.0f * fparg0)) << 8) | 0xA1) << 0x20)) >> 0x20;
  *((s64 *) (new_var + 0)) = temp_v1;
  *((s64 *) (new_var + 0x28)) = temp_v1;
}

