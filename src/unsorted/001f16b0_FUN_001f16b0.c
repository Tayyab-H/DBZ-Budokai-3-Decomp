#include "m2c_prelude.h"

void FUN_00209d20(s32);
void dispatch_descriptor_record_phase_callbacks(u8 *);
s32 pop_vu_register_states(u32);
s32 push_vu_register_state(const void *);
void save_vu_matrix_and_load_optional(const void *);
void set_resource_translation_context(u8 *, s32);
void transform_vectors_with_vu_matrix(const f32 [4][4]);
extern s32 D_00470238;
extern u8 *D_00470570;

void FUN_001f16b0(u8 *arg0)
{
  const u8 *var_a0;
  u8 *temp_s0;
  u128 matrix[4];
  u8 *dst;
  D_00470238 = 0;
  temp_s0 = arg0 + 0x30;
  set_resource_translation_context(*(u8 **)(arg0 + 0x34), 0x02003000);
  if (!(*(f32 *)(temp_s0 + 0x54) < *(f32 *)(temp_s0 + 0x50)))
  {
    push_vu_register_state(temp_s0 + 0x10);
    if (D_00470570) {
      var_a0 = D_00470570 + 0x60;
    } else {
      var_a0 = 0;
    }
    save_vu_matrix_and_load_optional(var_a0);
    transform_vectors_with_vu_matrix((const f32 (*)[4])(temp_s0 + 0x10));
    dst = (u8 *)matrix;
    /* VU0 macro code */
    asm volatile {
      sqc2 vf28, 0x0(dst)
      sqc2 vf29, 0x10(dst)
      sqc2 vf30, 0x20(dst)
      sqc2 vf31, 0x30(dst)
      vmove.xyzw vf28, vf24
      vmove.xyzw vf29, vf25
      vmove.xyzw vf30, vf26
      vmove.xyzw vf31, vf27
    }
    FUN_00209d20((s32)(u32)matrix);
    dispatch_descriptor_record_phase_callbacks(*(u8 **)(temp_s0 + 8));
    pop_vu_register_states(1);
  }
}
