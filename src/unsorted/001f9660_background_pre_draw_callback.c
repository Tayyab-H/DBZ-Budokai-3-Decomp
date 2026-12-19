#include "m2c_prelude.h"
void FUN_00133b50(s32, s32);
void FUN_00133d10(s32);
void FUN_00133d20(float, float);
void FUN_00133d50(float, float);
void dispatch_record_word_18_when_both_0x2800_flags_set(s32);
void emit_tiled_quad_packet(s16, void *, s32, s32, s32, float);
void flush_render_packet_batch(void);
void queue_zbuf_register_update(s32, s32);
void set_render_control_flag_0x80(s32);
extern u8 D_0044A9C0[];
extern u8 D_0044AE50[];
extern void *D_00470570;
extern s32 D_0051CCE0[];
extern s32 D_0051CD20[];
extern s32 D_0051CD2C[];
void background_pre_draw_callback(void)
{
  u128 sp20;
  s32 index;
  u8 *p;
  u32 count;
  u8 *record;
  if ((*((s8 *) (((u8 *) D_00470570) + 0x8975))) != 1)
  {
    index = *((s32 *) (((D_0044AE50 + (D_0051CCE0[0] * 0x5C)) + (D_0051CD20[0] * 32)) + 0x20));
    record = D_0044A9C0 + (index * 20);
    dispatch_record_word_18_when_both_0x2800_flags_set(index);
    p = (u8 *) (&sp20);
    count = (u32)sizeof(sp20);
    if (p != 0)
    {
      do
      {
        *p = 0;
        count--;
        p++;
      }
      while (count != 0);
    }
    FUN_00133b50(0, 0);
    queue_zbuf_register_update(0, 1);
    emit_tiled_quad_packet(0x102, &sp20, -1, 0, 0, 0.0f);
    flush_render_packet_batch();
    queue_zbuf_register_update(0, 0);
    if (D_0051CD2C[0] & 0x20)
    {
      set_render_control_flag_0x80(1);
      FUN_00133d10(*((s32 *) record));
      FUN_00133d50(*((float *) (record + 4)), *((float *) (record + 8)));
      FUN_00133d20(*((float *) (record + 12)), *((float *) (record + 16)));
    }
  }
}

