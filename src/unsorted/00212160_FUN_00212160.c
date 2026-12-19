#include "m2c_prelude.h"

void FUN_00209c50(void);
void FUN_00209d70(const void *);
void copy_vu_matrix_stack_top_or_load(void *);
void dispatch_descriptor_record_phase_callbacks(u8 *);
s32 pop_vu_register_states(u32);
s32 push_vu_register_state(const void *);
float scale_normalize_xyz_copy_and_return_length(float, float *, const float *);
void set_descriptor_context_pointer(void *);
void set_resource_translation_context(u8 *, s32);
extern s32 D_00470238;
extern u8 *volatile D_00470570;

void FUN_00212160(u8 *arg0)
{
  u128 storage40;
  u8 *new_var2;
  u128 storage30;
  u8 *vu_ptr1;
  u8 *temp_a0;
  u8 *temp_a0_2;
  s8 *new_var;
  s32 var_v0;
  u8 *temp_s0;
  u8 *temp_v0;
  temp_s0 = arg0 + 0x20;
  if ((*((s32 *) ((new_var = (s8 *) arg0) + 0x10))) != 0)
  {
    D_00470238 = 0;
    temp_a0 = *((u8 **) (((s8 *) temp_s0) + 0x20));
    if (temp_a0 != 0)
    {
      set_resource_translation_context(temp_a0, *((s32 *) (((s8 *) temp_s0) + 0x28)));
    }
    temp_a0_2 = *((u8 **) (((s8 *) temp_s0) + 0x24));
    if (temp_a0_2 != 0)
    {
      set_descriptor_context_pointer(temp_a0_2);
    }
    push_vu_register_state(0);
    {
      u8 *vu_ptr0 = D_00470570 + 0x60;
      /* VU0 macro code */
asm volatile {
lqc2 vf28, 0(vu_ptr0)
lqc2 vf29, 0x10(vu_ptr0)
lqc2 vf30, 0x20(vu_ptr0)
lqc2 vf31, 0x30(vu_ptr0)
}
    }
    vu_ptr1 = (u8 *)&storage30;
    {
      u8 *vu_ptr0;
      vu_ptr0 = *(u8 **)(D_00470570 + 0x264);
      /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(vu_ptr0)
lqc2 vf2, 0(temp_s0)
vsub.xyz vf1, vf1, vf2
sqc2 vf1, 0(vu_ptr1)
}
    }
    FUN_00209d70(&storage30);
    temp_v0 = D_00470570;
    if (temp_v0 != 0) { var_v0 = *(const s32 *)(temp_v0 + 0x88ec); }
    else
    {
      var_v0 = 0;
    }
    if (var_v0 == 0)
    {
      scale_normalize_xyz_copy_and_return_length(*(const float *)(temp_s0 + 0x30), (float *)&storage40, (const float *)(temp_s0 + 0x10));
      {
        u8 *vu_ptr0 = (u8 *)&storage40;
        /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(temp_s0)
lqc2 vf2, 0(vu_ptr0)
vadd.xyz vf1, vf1, vf2
sqc2 vf1, 0(temp_s0)
}
      }
    }
    copy_vu_matrix_stack_top_or_load(0);
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(temp_s0)
vmulax.xyzw acc, vf28, vf1x
vmadday.xyzw acc, vf29, vf1y
vmaddaz.xyzw acc, vf30, vf1z
vmaddw.xyzw vf31, vf31, vf0w
}
    dispatch_descriptor_record_phase_callbacks(*((u8 **) (((s8 *) arg0) + 0x10)));
    pop_vu_register_states(1);
    FUN_00209c50();
  }
}
