#include "m2c_prelude.h"

typedef struct { f32 x, y, z, w; } V4;
M2C_UNK FUN_001c37f0(void *, V4 *);
M2C_UNK apply_character_animation_constraint_transform();
M2C_UNK scale_normalize_xyz_copy_and_return_length(V4 *, V4 *, f32);
M2C_UNK update_character_contact_query_state();
extern u8 *D_00470570;

void FUN_001bed60(u8 *arg0)
{
  V4 v;
  f32 temp_f20;
  f32 var_f1;
  u8 *temp_v1;
  temp_f20 = (*((f32 *) (((s8 *) D_00470570) + 0x88F0))) * (*((f32 *) (((s8 *) arg0) + 0xC9C)));
  FUN_001c37f0(arg0, &v);
  var_f1 = *((f32 *) (((s8 *) arg0) + 0xB64));
  if (var_f1 == 0.0f)
  {
    var_f1 = 0.4f;
  }
  v.x *= 0.4f;
  v.z *= 0.4f;
  scale_normalize_xyz_copy_and_return_length(&v, &v, var_f1 * temp_f20);
  temp_v1 = arg0 + 0x40;
  {
    u8 *vu_ptr0 = (u8 *) (&v);
    /* VU0 macro code */
asm {
lqc2 vf1, 0(temp_v1)
lqc2 vf2, 0(vu_ptr0)
vadd.xyz vf1, vf1, vf2
sqc2 vf1, 0(temp_v1)
}
  }
  apply_character_animation_constraint_transform(arg0, -1);
  update_character_contact_query_state(arg0, 0);
  if (*((s8 *) (((s8 *) arg0) + 0x1FF9)) == 0)
  {
    *((f32 *) (((s8 *) arg0) + 0x44)) = (f32) (*((f32 *) (((s8 *) arg0) + 0x1844)));
  }
  *((s32 *) (((s8 *) arg0) + 0x17BC)) = 0x3DCCCCCD;
}
