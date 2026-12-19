#include "m2c_prelude.h"

s32 advance_pseudorandom_state();
f32 measure_maximum_context_planar_distance();
extern M2C_UNK D_0058BBB0[];

s32 try_enter_character_resource_action_mode_6(u8 *arg0)
{
  f32 temp_f0;
  s32 temp_a2;
  int var_s0;
  u8 *temp_s0;
  u8 *temp_s2;
  u8 *temp_s1;
  volatile unsigned short new_var;
  u8 *temp_s3;
  unsigned int new_var2;
  temp_s0 = *((u8 **) (((s8 *) arg0) + 0x1354));
  temp_s3 = temp_s0;
  temp_a2 = *((s32 *) (((s8 *) arg0) + 0x1350));
  temp_s2 = (&(*(temp_s0 = D_0058BBB0))) + (temp_a2 * 0xC0);
  temp_s1 = *((u8 **) (((s8 *) temp_s2) + 8));
  temp_s0 = &(*D_0058BBB0);
  var_s0 = *((u8 *) (((s8 *) temp_s1) + 0x110));
  temp_s0 = temp_s0 + ((*((s32 *) (((s8 *) temp_s3) + 0x1350))) * 0xC0);
  temp_f0 = measure_maximum_context_planar_distance(0, &(*D_0058BBB0), temp_a2);
  if ((((*((s8 *) (((s8 *) temp_s3) + 0x2003))) != 0) && (temp_f0 < 20.0f)) && (!(((*((f32 *) (((s8 *) arg0) + 0xCB8))) - (*((f32 *) (((s8 *) arg0) + 0x1848)))) < 10.0f)))
  {
    var_s0 = *((u8 *) (((s8 *) temp_s1) + 0x10F));
    if (!((*((f32 *) (((s8 *) temp_s0) + 0x50))) < 90.0f))
    {
      var_s0 = *((u8 *) (((s8 *) temp_s1) + 0x110));
    }
    new_var2 = advance_pseudorandom_state(0x20);
    if (((u32) (((u32) (new_var2 / 10)) % 100U)) < var_s0)
    {
      *((s16 *) (((s8 *) temp_s2) + 0x1C)) = 6;
      return 1;
    }
  }
  return 0;

}







