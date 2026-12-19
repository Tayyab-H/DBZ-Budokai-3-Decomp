#include "m2c_prelude.h"

extern u8 *D_00470228;
extern s32 D_00470290;
extern s32 D_00470294;
extern s32 D_00470298;

void append_render_packet_record(s32 arg0, s32 arg1)
{
  u8 *base;
  base = D_00470228;
  *((s32 *) (base + 0)) = arg0;
  *((s64 *) (base + 8)) = 0x3D;
  *((s8 *) (base + 0x17)) = (s8) (0xFF - arg1);
  *((s64 *) (base + 0x18)) = 0xA;
  D_00470228 = base + 0x20;
  D_00470290 += 2;
  D_00470294 += 2;
  D_00470298 += 2;
}


