#include "m2c_prelude.h"

M2C_UNK FUN_0026b770();
M2C_UNK FUN_0026b880();
void *memset_001258f8(void *, s32, u32);
s32 query_render_animation_mask(s32, f32);
extern f32 D_004703BC;
extern u8 *D_004707E0;
extern void FUN_0026b560(void);

void FUN_0026cc30(u8 *arg0)
{
  u8 *temp_s1;
  u8 *temp_s0;
  void (*callback)(void);
  u8 *state;
  s32 mask;
  u8 *temp_v0;
  temp_s1 = arg0 + 0x30;
  FUN_0026b770();
  FUN_0026b880();
  mask = -1;
  mask &= query_render_animation_mask(*((s32 *) ((*((u8 **) ((*((u8 **) (D_004707E0 + 0x24))) + 0x1C))) + ((*((s32 *) (D_004707E0 + 0xF0))) * 4))), ((f32) (*((s32 *) (D_004707E0 + 0xF8)))) * D_004703BC);
  if (mask == 0xFF)
  {
    state = D_004707E0;
    *((s32 *) (state + 0x1E0)) = 0x13;
    *((s32 *) (state + 0x1E8)) = 0;
    temp_s0 = D_004707E0 + 0x210;
    *((s32 *) temp_s0) = 0x36;
    *((s32 *) (temp_s0 + 8)) = 0;
    memset_001258f8(temp_s0 + 0x10, 0, 0x20);
    ((s32 *) (temp_s0 + 0x10))[*((s32 *) (D_004707E0 + 0x54))] = 0x39;
    state = D_004707E0;
    temp_v0 = state + 0xF0;
    *((s32 *) temp_v0) = 0x41;
    *((s32 *) (temp_v0 + 8)) = 0;
    memset_001258f8(temp_v0 + 0x10, 0, 0x20);
    *((s32 *) (temp_s1 + 8)) = *((s32 *) (D_004707E0 + 0x54));
    *((s32 *) (temp_s1 + 0xC)) = 3;
    if (FUN_0026b560 == 0) callback = 0; else callback = FUN_0026b560;
    *((void (**)(void)) (arg0 + 0x1C)) = callback;
  }
}



