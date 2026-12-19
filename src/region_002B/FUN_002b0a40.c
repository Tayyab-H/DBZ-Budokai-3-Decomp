#include "m2c_prelude.h"

M2C_UNK FUN_0012fbb0();
void configure_view_projection_state(void *, f32, f32);
M2C_UNK fill_default_view_projection_parameters();
M2C_UNK initialize_identity_matrix();
M2C_UNK memset_001258f8();
M2C_UNK prepare_dual_context_records();
M2C_UNK queue_gs_scissor_rect();
M2C_UNK set_character_resource_file_mode();
M2C_UNK transform_four_vectors_with_two_global_matrices();
extern s8 D_004703F4;
extern s32 D_004708F0;
extern f32 D_004708F8;
extern u8 D_005ABA80[];
extern u8 D_005BC180[];
extern u8 D_005BC440[];
extern u8 D_005BC560[];
extern u8 D_005BC9E0[];
extern u8 D_005BCD20[];
extern u8 D_005BCF20[];

void FUN_002b0a40(s32 arg0)
{
  f32 var_f0;
  D_004708F0 = 0;
  memset_001258f8(D_005ABA80 + (arg0 * 0x8380), 0, 0x8380);
  memset_001258f8(D_005BC9E0 + (arg0 * 0x1A0), 0, 0x1A0);
  memset_001258f8(D_005BC180 + (arg0 * 0x160), 0, 0x160);
  memset_001258f8(D_005BC440 + (arg0 * 0x90), 0, 0x90);
  memset_001258f8(D_005BC560 + (arg0 * 0x240), 0, 0x240);
  memset_001258f8(D_005BCD20 + (arg0 * 0xA0), 0, 0xA0);
  initialize_identity_matrix(0);
  memset_001258f8(D_005BCF20, 0, 0x60);
  fill_default_view_projection_parameters(D_005BCF20);
  configure_view_projection_state(D_005BCF20, 0.0f, 0.0f);
  transform_four_vectors_with_two_global_matrices(0);
  queue_gs_scissor_rect(0, 0);
  if (D_004703F4 != 3)
  {
    var_f0 = 1.0f;
  }
  else
  {
    var_f0 = 1.2f;
  }
  D_004708F8 = var_f0;
  FUN_0012fbb0();
  prepare_dual_context_records(2);
  set_character_resource_file_mode(0);
}

