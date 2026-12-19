#include "m2c_prelude.h"

void FUN_00143d60(s32, s32, s32, s32);
void FUN_00143f20(s32, s32, f32);
s32 query_render_animation_mask(s32, f32);
M2C_UNK update_scene_runtime_mode_rendering();
extern f32 D_004703BC;
extern u8 *D_00470930;
extern u16 D_00492FCE[];
extern u16 D_00493086[];
extern f32 D_004E0614[];
extern void transition_scene_runtime_mode_back_to_tick();

void tick_scene_runtime_mode_state(u8 *arg0)
{
  void *fn;
  s32 mode;
  s32 temp_v0;
  u8 *new_var;
  u8 *temp_v1;
  u8 *runtime = D_00470930;
  temp_v1 = runtime + 0x30;
  if ((*((s32 *) (runtime + 0x4C))) >= 3)
  {
    *((s32 *) (temp_v1 + 0x20)) += 1;
  }
  update_scene_runtime_mode_rendering();
  mode = *((s32 *) (arg0 + 0x4C));
  new_var = arg0 + 0x30;
  if (mode != 4)
  {
    temp_v0 = query_render_animation_mask(*((s32 *) (*((s32 *) (*((s32 *) (new_var + 0xC)) + 0x1C)) + ((mode >= 5) * 4))), (f32) (*((s32 *) (new_var + 0x20))) * D_004703BC);
    mode = *((s32 *) (new_var + 0x1C));
    switch (mode)
    {
      case 3:
        if (temp_v0 == 0xFF)
        {
          *((s32 *) (new_var + 0x1C)) = 4;
        }
        break;

      case 5:
        if (temp_v0 == 0xFF)
        {
          *((s32 *) (new_var + 0x1C)) = 6;
          fn = (&transition_scene_runtime_mode_back_to_tick == (void *)0) ? (void *)0 : (void *)&transition_scene_runtime_mode_back_to_tick;
          *(void **)(arg0 + 0x1C) = fn;
        }
        break;
    }
  }
  else
  {
    if (((*D_00492FCE) | (*D_00493086)) & 0x5000)
    {
      FUN_00143f20(0, 0, *D_004E0614);
      if (!((*D_004E0614) <= 0.0f))
      {
        FUN_00143d60(0, 0, 0x16, 0);
      }
      *((s32 *) (new_var + 0x1C)) = 5;
      *((s32 *) (new_var + 0x20)) = 0;
    }
  }
}





