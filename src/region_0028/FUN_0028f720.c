#include "m2c_prelude.h"

void FUN_0012f2c0(void);
void configure_view_projection_state(void *p, float a, float b);
void fill_default_view_projection_parameters(void *p);
void pop_vu_register_states(s32);
void process_transform_matrix_descriptor(u8 **);
void push_vu_register_state(s32);
void set_resource_translation_context(u8 *, s32);
void set_vu_matrix_translation_xyz(float, float, float);
void transform_four_vectors_with_two_global_matrices(const void *);
extern f32 D_003F0800[];
extern u8 *D_004708A4;
extern f32 D_00495718[];
extern f32 D_0049571C[];
extern f32 D_00495720[];
extern f32 D_00495724[];
extern f32 D_00495758[];
extern f32 D_0049575C[];
extern f32 D_00495760[];
extern f32 D_00495764[];

void FUN_0028f720(void)
{
  s32 sp70[4] __attribute__((aligned(16)));
  s32 sp10[24];
  *D_00495718 = *((f32 *) (((s8 *) D_004708A4) + 0x1AB8));
  *D_00495758 = *((f32 *) (((s8 *) D_004708A4) + 0x1ABC));
  *D_0049571C = *((f32 *) (((s8 *) D_004708A4) + 0x1AC0));
  *D_0049575C = *((f32 *) (((s8 *) D_004708A4) + 0x1AC4));
  *D_00495720 = *((f32 *) (((s8 *) D_004708A4) + 0x1AC8));
  *D_00495760 = *((f32 *) (((s8 *) D_004708A4) + 0x1ACC));
  *D_00495724 = *((f32 *) (((s8 *) D_004708A4) + 0x1AD0));
  *D_00495764 = *((f32 *) (((s8 *) D_004708A4) + 0x1AD4));
  push_vu_register_state(0);
  fill_default_view_projection_parameters(sp10);
  configure_view_projection_state(sp10, 0.0f, 0.0f);
  transform_four_vectors_with_two_global_matrices(D_003F0800);
  {
    u8 *vu_ptr0 = (u8 *) (sp70);
    /* VU0 macro code */
asm volatile {
sqc2 vf31, 0(vu_ptr0)
}
  }
  { f32 x=0.0f; f32 y=0.0f; f32 z=0.0f; set_vu_matrix_translation_xyz(x,y,z); }
  set_resource_translation_context(*((u8 **) (((s8 *) D_004708A4) + 0x274)), 0x400000);
  process_transform_matrix_descriptor(*((u8 ***) (((s8 *) D_004708A4) + 0x230)));
  set_resource_translation_context(*((u8 **) (((s8 *) D_004708A4) + 0x278)), 0x410000);
  process_transform_matrix_descriptor(*((u8 ***) (((s8 *) D_004708A4) + 0x234)));
  FUN_0012f2c0();
  pop_vu_register_states(1);
}


