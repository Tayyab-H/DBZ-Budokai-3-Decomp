#include "m2c_prelude.h"
#include <stdint.h>
void FUN_00209c50(void);
void FUN_00209d70(const void *);
s32 FUN_00243dc0(s32);
void copy_vu_matrix_stack_top_or_load(const void *);
void dispatch_descriptor_record_phase_callbacks(u8 *);
s32 pop_vu_register_states(u32);
s32 push_vu_register_state(const void *);
void set_resource_translation_context(const void *,u32);
extern s32 D_00470238;
extern u8 *D_00470570;
static inline u8 *state_ptr(u8 *p) {
    if (p) return p + 0x60;
    return 0;
}
void FUN_0021a500(u8 *arg0)
{
  union { u128 aligned; f32 f[4]; } sp40;
  s32 temp_s0;
  s32 temp_a3;
  u8 *temp_s2;
  u8 *temp_v0;
  u8 *temp_a2;
  u8 *var_a0;
  u8 *src;
  u8 *dst;
  temp_s0 = *((s16 *) (arg0 + 0x54));
  temp_s2 = *((u8 **) (arg0 + 0x30));
  D_00470238 = 0;
  temp_v0 = (u8 *)(uintptr_t)(u32)FUN_00243dc0(*(s32 *)(temp_s2 + 0x1350));
  temp_a3 = (*((s32 *) (temp_v0 + 8))) + temp_s0;
  temp_a2 = (u8 *)&((const void **)(temp_v0 + 0x14))[temp_a3];
  set_resource_translation_context(*(const void **)temp_a2, *(u32 *)(temp_s2 + 0x1350) * 0x600u + 0x03004000u + (u32)temp_s0 * 0x30u);
  var_a0 = state_ptr(D_00470570);
  push_vu_register_state(var_a0);
  src = *((u8 **) (D_00470570 + 0x264));
  dst = (u8 *) (&sp40);
  /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
lqc2 vf2, 0(arg0)
vsub.xyz vf1, vf1, vf2
sqc2 vf1, 0(dst)
}
  FUN_00209d70(sp40.f);
  if ((*(&(*((s32 *) (arg0 + 0x40))))) != 0)
  {
    copy_vu_matrix_stack_top_or_load(0);
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(arg0)
vmulax.xyzw ACC, vf28, vf1x
vmadday.xyzw ACC, vf29, vf1y
vmaddaz.xyzw ACC, vf30, vf1z
vmaddw.xyzw vf31, vf31, vf0w
}
    dispatch_descriptor_record_phase_callbacks(*(u8 **)(arg0 + 0x40));
  }
  pop_vu_register_states(1);
  FUN_00209c50();
}
