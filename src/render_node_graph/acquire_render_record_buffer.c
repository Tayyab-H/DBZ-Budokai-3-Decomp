#include "m2c_prelude.h"

void build_render_record_from_timeline(s32 a, s32 b, f32 c);
M2C_UNK memset_001258f8();
extern s32 D_004706AC;
extern s32 D_004706B0;
extern s32 D_004706B8;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x0, 0x10, 0x14, 0x18, 0x1c, 0x20, 0x24, 0x28, 0x2c, 0x30, 0x34], gap at: 0x8. */
s32 acquire_render_record_buffer(s32 arg0, f32 fparg0)
{
  s32 temp_s1;
  temp_s1 = *((s32 *) (D_004706AC + (D_004706B0 * 4)));
  D_004706B0 += 1;
  if (D_004706B0 == D_004706B8)
  {
    D_004706B0 = 0;
  }
  memset_001258f8(temp_s1, 0, 0x60);
  if (arg0 != 0)
  {
    build_render_record_from_timeline(arg0, temp_s1, fparg0);
  }
  return temp_s1;
}

