#include "m2c_prelude.h"

void update_mapped_short_track_values(f32, s32, s32);
extern f32 D_0051CD24[];

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x0, 0x10, 0x14, 0x18, 0x1c, 0x20, 0x24, 0x28, 0x2c, 0x30, 0x34], gap at: 0x8. */
void advance_effect_timeline_track(u8 *arg0)
{
  unsigned int new_var5;
  int new_var7;
  int new_var8;
  s8 *new_var9;
  int new_var6;
  f32 temp_f20;
  s8 *new_var4;
  u8 *new_var;
  s8 *new_var2;
  int new_var3;
  s32 temp_s1;
  u8 *temp_s0;
  temp_f20 = *D_0051CD24;
  temp_s0 = *((u8 **) (((s8 *) arg0) + 0xC));
  if ((!(temp_f20 < 0.0f)) && ((*((s32 *) (((s8 *) temp_s0) + 0x18))) != 0))
  {
    temp_s1 = (((*((s32 *) (((s8 *) temp_s0) + 8))) + 1) << (new_var6 = 0x10)) | (new_var5 = *((s32 *) (((s8 *) temp_s0) + 0x10)));
    new_var6 = 4;
    new_var3 = new_var6;
    new_var9 = (s8 *) temp_s0;
    new_var7 = ((temp_s1 >> 0x10) - 1) * new_var3;
    new_var4 = new_var9;
    new_var8 = new_var6 * (new_var6 * (temp_s1 & 0xFFFF));
    update_mapped_short_track_values(*((f32 *) (new_var9 + 4)), *((s32 *) (new_var9 + 0)), temp_s1);
    *((f32 *) (((s8 *) (new_var = temp_s0)) + 4)) = (f32) ((*((f32 *) (new_var4 + 4))) + (((float) (*((f32 *) (new_var9 + 0x14)))) * temp_f20));
    new_var2 = new_var4;
    new_var5 = *((s32 *) (((s8 *) (*((u8 **) (((s8 *) (new_var7 + (*((s32 *) (new_var2 + 0))))) + new_var6)))) + 0x14));
    if (!((*((f32 *) (new_var9 + 4))) < ((f32) (*((s32 *) (((s8 *) (new_var8 + new_var5)) + 8))))))
    {
      *((f32 *) (new_var2 + 4)) = 0.0f;
    }
  }
}




