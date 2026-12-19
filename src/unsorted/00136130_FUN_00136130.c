#include "m2c_prelude.h"

extern void emit_render_packet_state(s32);
extern const u128 D_0045F4E0;
extern s32 D_00470228;
extern s32 D_00470290;
extern s32 D_00470294;
extern s32 D_00470298;
extern f32 D_0047CA90[];
extern f32 D_0047CA94[];

void FUN_00136130(const void *source_header, const f32 *xy, const void *source_quad)
{
  u8 *packet;
  if (D_00470298 >= 0x20) {
    emit_render_packet_state(-1);
  }
  packet = (u8 *) (u32) (D_00470228 - 0x10);
  {
    const void *header = source_header;
    /* VU0 macro code */
    asm volatile {
      lqc2 vf1, 0(header)
      sqc2 vf1, 0(packet)
    }
  }
  *(f32 *)(packet + 0x10) = xy[0] * D_0047CA90[0];
  *(f32 *)(packet + 0x14) = xy[1] * D_0047CA94[0];
  *(f32 *)(packet + 0x18) = 0.0f;
  *(f32 *)(packet + 0x1C) = 0.0f;
  {
    const void *quad = source_quad;
    u8 *payload = packet + 0x20;
    /* VU0 macro code */
    asm {
      lqc2 vf1, 0(quad)
      sqc2 vf1, 0(payload)
    }
  }
  {
    u8 *trailer = packet + 0x30;
    const void *template_quad = &D_0045F4E0;
    /* VU0 macro code */
    asm {
      lqc2 vf1, 0(template_quad)
      sqc2 vf1, 0(trailer)
    }
  }
  D_00470228 = (s32)(u32)(packet + 0x40);
  D_00470290 += 3;
  D_00470294 += 3;
  D_00470298 += 1;
}
