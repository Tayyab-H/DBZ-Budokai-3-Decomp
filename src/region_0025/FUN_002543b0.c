#include "results_panel_task.h"

s32 FUN_0021c460(s32);
s32 FUN_00259cc0(s32, s32);

void FUN_002543b0(PanelState *arg0)
{
  u8 *s3;
  s32 v;
  s32 a1;
  s32 r;
  s32 i;
  u8 *s3x = (u8 *)arg0->render_task + 0x30;
  s3 = s3x;
  for (i = 0; i < 2; i++)
  {
    v = FUN_0021c460(arg0->characters[i]);
    if (v == -1)
      v = 2;
    if (find_character_animation_scale_key_index(arg0->characters[0]) & 1)
      a1 = ((find_character_animation_scale_key_index(arg0->characters[i]) & 1) * 2) + 0xA2;
    else
      a1 = ((find_character_animation_scale_key_index(arg0->characters[i]) & 1) * 2) + 0xA1;
    r = FUN_00259cc0(*(s32 *)(s3 + 4), a1);
    if (r != 0)
      set_render_record_value((Node *)r, 0, (f32)v);
  }
}
