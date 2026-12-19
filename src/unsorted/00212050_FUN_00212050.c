#include "m2c_prelude.h"

void apply_quaternion_transform_to_vu_matrix(const void *, const void *);
void build_half_angle_quaternion(f32 [4], const f32 [4], const f32 [4]);
void dispatch_descriptor_record_phase_callbacks(u8 *);
s32 pop_vu_register_states(u32);
s32 push_vu_register_state(const void *);
#include "vector_math.h"
void set_descriptor_context_pointer(void *);
void set_resource_translation_context(u8 *, s32);
typedef union { s128 value; f32 lanes[4]; } Vec;
extern Vec D_0044B910[];
extern s32 D_00470238;
extern u8 *D_00470570;

void FUN_00212050(u8 *arg0)
{
  Vec sp50;
  Vec sp40;
  Vec sp30;
  Vec *src40;
  Vec *dst40;
  u8 *temp_s0;
  u8 *temp_a0;
  s32 gate;
  u8 *owner;
  src40 = D_0044B910;
  dst40 = &sp40;
  *dst40 = *src40;
  temp_s0 = arg0 + 0x20;
  if (*((s32 *) (arg0 + 0x10)))
  {
    D_00470238 = 0;
    temp_a0 = *((u8 **) (temp_s0 + 0x20));
    if (temp_a0)
    {
      set_resource_translation_context(temp_a0, *((s32 *) (temp_s0 + 0x28)));
    }
    temp_a0 = *((u8 **) (temp_s0 + 0x24));
    if (temp_a0)
    {
      set_descriptor_context_pointer(temp_a0);
    }
    owner = D_00470570;
    gate = owner != 0 ? *(const s32 *)(owner + 0x88ec) : 0;
    if (gate == 0)
    {
      u8 *src;
      (void)scale_normalize_xyz_copy_and_return_length(*(f32 *)(temp_s0 + 0x30), sp50.lanes, (const f32 *)(temp_s0 + 0x10));
      src = (u8 *) (&sp50);
      /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(temp_s0)
lqc2 vf2, 0(src)
vadd.xyz vf1, vf1, vf2
sqc2 vf1, 0(temp_s0)
}
    }
    push_vu_register_state(0);
    build_half_angle_quaternion(sp30.lanes, sp40.lanes, (const f32 *)(temp_s0 + 0x10));
    apply_quaternion_transform_to_vu_matrix(&sp30, temp_s0);
    dispatch_descriptor_record_phase_callbacks(*((u8 **) (arg0 + 0x10)));
    pop_vu_register_states(1);
  }
}
