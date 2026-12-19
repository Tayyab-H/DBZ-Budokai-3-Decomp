#include "m2c_prelude.h"

M2C_UNK FUN_00209c50();
M2C_UNK FUN_00209d20();
void FUN_0020d290(void *, void *, s32, float);
extern void FUN_0020d5c0(void *output, const void *source, const void *position, s32 mode);
M2C_UNK dispatch_descriptor_record_phase_callbacks();
M2C_UNK initialize_identity_matrix();
M2C_UNK pop_vu_register_states();
M2C_UNK push_vu_register_state();
M2C_UNK set_descriptor_context_pointer();
M2C_UNK set_resource_translation_context();
M2C_UNK transform_vectors_with_vu_matrix();
extern s32 D_00470238;
extern s32 D_00470570;

typedef struct { u8 pad[0x10]; s32 x10; u8 pad2[8]; s16 x1c; } S;
void FUN_002116b0(S *arg0)
{
  float sp80[4] __attribute__((aligned(16)));
  float sp40[4][4] __attribute__((aligned(16)));
  s16 temp_a2;
  s32 temp_a0;
  s32 temp_a0_2;
  s32 temp_v1;
  u8 *temp_s1;
  u8 *temp_s0;
  temp_s1 = (u8 *)arg0 + 0x20;
  temp_a2 = arg0->x1c;
  temp_s0 = (unsigned char *) ((D_00470570 + (temp_a2 * 0x2020)) + 0x830);
  if (arg0->x10 != 0)
  {
    D_00470238 = 0;
    temp_a0 = *((s32 *) (((s8 *) temp_s1) + 0x20));
    if (temp_a0 != 0)
    {
      set_resource_translation_context(temp_a0, *((s32 *) (((s8 *) temp_s1) + 0x28)), temp_a2);
    }
    temp_a0_2 = *((s32 *) (((s8 *) temp_s1) + 0x24));
    if (temp_a0_2 != 0)
    {
      set_descriptor_context_pointer(temp_a0_2);
    }
    {
      u8 *vu_ptr0 = (u8 *) (&sp80);
      /* VU0 macro code */
asm {
lqc2 vf1, 0(temp_s1)
sqc2 vf1, 0(vu_ptr0)
}
    }
    temp_v1 = *((s32 *) (((s8 *) temp_s1) + 0x2C));
    if (temp_v1 & 1)
    {
      if (temp_v1 & 0x40)
      {
        FUN_0020d290(&sp80, *((u8 **) (((s8 *) temp_s0) + 0x1354)), *((s32 *) (((s8 *) temp_s1) + 0x3C)), *((f32 *) (((s8 *) temp_s1) + 8)));
      }
      else
      {
        FUN_0020d290(&sp80, temp_s0, *((s32 *) (((s8 *) temp_s1) + 0x3C)), *((f32 *) (((s8 *) temp_s1) + 8)));
      }
    }
    initialize_identity_matrix(&sp40);
    FUN_0020d5c0(&sp40, 0, &sp80, 7);
    push_vu_register_state(D_00470570 + 0x60);
    transform_vectors_with_vu_matrix(&sp40);
    FUN_00209d20(0);
    {
      u8 *vu_ptr0 = (u8 *) (&sp40);
      /* VU0 macro code */
asm {
lqc2 vf28, 0(vu_ptr0)
lqc2 vf29, 0x10(vu_ptr0)
lqc2 vf30, 0x20(vu_ptr0)
lqc2 vf31, 0x30(vu_ptr0)
}
    }
    dispatch_descriptor_record_phase_callbacks(arg0->x10);
    pop_vu_register_states(1);
    FUN_00209c50();
  }
}
