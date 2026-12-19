#include "m2c_prelude.h"

M2C_UNK FUN_00143d60();
void FUN_00143f20(s32 a, s32 b, f32 c);
M2C_UNK begin_fade_increment_with_callbacks();
M2C_UNK initialize_game_mode_runtime();
extern s32 D_00470600;
extern u16 D_00492FCE[];
extern u16 D_00493086[];
extern s32 D_004B4B68[];
extern s8 D_004B4BB1[];
extern s8 D_004B4BB2[];
extern f32 D_004E0614[];
extern void FUN_001f0820();
extern void finish_mode_0x03_fade();

void tick_mode_0x03_fade(u8 *arg0)
{
  s32 temp_v1;
  void *callback;
  s32 var_v1;
  if ((*D_004B4BB1) != 0)
  {
    initialize_game_mode_runtime(*D_004B4BB2);
    var_v1 = 1;
  }
  else
  {
    var_v1 = 0;
  }
  if (var_v1 == 0)
  {
    if (((*D_00492FCE) | (*D_00493086)) & 8)
    {
      FUN_00143f20(0, 0, D_004E0614[0]);
      if (!(D_004E0614[0] <= 0.0f))
      {
        FUN_00143d60(0, 0, 0, 0);
      }
      callback = (&finish_mode_0x03_fade == (void *)0) ? (void *)0 : (void *)&finish_mode_0x03_fade;
      *(void **)(arg0 + 0x1C) = callback;
      begin_fade_increment_with_callbacks(-1, &FUN_001f0820, 0);
    } else {
    temp_v1 = (*D_004B4B68) - 1;
    *D_004B4B68 = temp_v1;
    if (temp_v1 == 0)
    {
      callback = (&finish_mode_0x03_fade == (void *)0) ? (void *)0 : (void *)&finish_mode_0x03_fade;
      *(void **)(arg0 + 0x1C) = callback;
      begin_fade_increment_with_callbacks(-1, &FUN_001f0820, 0);
    } else if (D_00470600 != (-1))
    {
      callback = (&finish_mode_0x03_fade == (void *)0) ? (void *)0 : (void *)&finish_mode_0x03_fade;
      *(void **)(arg0 + 0x1C) = callback;
      begin_fade_increment_with_callbacks(-1, &FUN_001f0820, 0);
    }
  }
  }
}
