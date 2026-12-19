#include "m2c_prelude.h"

void apply_motion_object_blend(u8 *, f32, f32);
void update_motion_parameter_sets(u8 *, s32);

void apply_motion_track_sample_to_object(u8 *arg0, f32 fparg0)
{
  u32 temp_a3;
  s32 var_a1;
  s8 temp_a1;
  s32 temp_v1;
  s32 off;
  u8 *temp_a2;
  u8 *temp_s0;
  temp_a1 = *(s8 *)(arg0 + 0x4F);
  temp_s0 = *(u8 **)arg0;
  temp_v1 = *(s8 *)(arg0 + 0x4D);
  if (temp_a1 != *(s8 *)(arg0 + 0x4E) || temp_v1 != *(s8 *)(arg0 + 0x4C))
  {
    temp_a3 = ((*(s32 *)(arg0 + 4) + 1) << 0x10) | (temp_a1 + temp_v1 * 6);
    temp_a2 = temp_s0 + 0x41C;
    if (*(s32 *)temp_a2 != temp_a3)
    {
      var_a1 = 0;
      if (var_a1 < *(s32 *)(temp_s0 + 0x418))
      {
        off = 0;
        do
        {
          var_a1 += 1;
          *(s32 *)(*(s32 *)(temp_a2 + 0x10) + off + 0x30) = -1;
          *(s32 *)(*(s32 *)(temp_a2 + 0x10) + off + 0x34) = -1;
          *(s32 *)(*(s32 *)(temp_a2 + 0x10) + off + 0x38) = -1;
          off += 0x40;
        }
        while (var_a1 < *(s32 *)(temp_s0 + 0x418));
      }
      *(s32 *)(temp_a2 + 0xC) = 0xBF800000;
    }
    *(s32 *)temp_a2 = temp_a3;
    *(f32 *)(temp_s0 + 0x424) = (f32)(*(s32 *)(((temp_a3 & 0xFFFF) * 0x10) + *(s32 *)(*(u8 **)(&((u8 **)(temp_s0 + 0x46C))[((s32)temp_a3 >> 0x10) - 1]) + 0x14) + 8) - 1);
    update_motion_parameter_sets(temp_s0, 0);
  }
  apply_motion_object_blend(temp_s0, 0.0f, fparg0);
}
