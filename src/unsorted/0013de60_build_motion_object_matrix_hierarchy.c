#include "m2c_prelude.h"

void apply_quaternion_transform_to_vu_matrix(const void *, const void *);
void copy_vu_matrix_stack_top_or_load(void *);
s32 pop_vu_register_states(u32);
s32 push_vu_register_state(const void *);
extern u8 *volatile D_00470300;

void build_motion_object_matrix_hierarchy(u8 *arg0)
{
  u8 *temp_v0;
  u8 *var_s0;
  var_s0 = arg0;
  push_vu_register_state(0);
  goto test;
  body:
  {
    {
      u8 *vu_ptr0 = (u8 *) (var_s0 + 0x10);
      /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(vu_ptr0)
vmulax.xyzw acc, vf28, vf1x
vmadday.xyzw acc, vf29, vf1y
vmaddaz.xyzw acc, vf30, vf1z
vmaddw.xyzw vf31, vf31, vf0w
}
    }
    apply_quaternion_transform_to_vu_matrix(var_s0, 0);
    temp_v0 = D_00470300;
    /* VU0 macro code */
asm volatile {
sqc2 vf28, 0(temp_v0)
sqc2 vf29, 0x10(temp_v0)
sqc2 vf30, 0x20(temp_v0)
sqc2 vf31, 0x30(temp_v0)
}
    D_00470300 += 0x40;
    if (*(u8 *volatile *)(var_s0 + 0x38) != 0)
    {
      build_motion_object_matrix_hierarchy(*(u8 *volatile *)(var_s0 + 0x38));
    }
    var_s0 = *((u8 **) (((s8 *) var_s0) + 0x3C));
    copy_vu_matrix_stack_top_or_load(0);
  }
  test:
  if (var_s0 != 0) goto body;

  pop_vu_register_states(1);
}
