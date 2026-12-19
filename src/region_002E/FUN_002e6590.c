#include "m2c_prelude.h"
M2C_UNK FUN_00131d00(void *, s32, f32, f32);
M2C_UNK FUN_0028df20();
M2C_UNK FUN_0028dfc0();
M2C_UNK FUN_002e5170();
M2C_UNK append_render_queue_record();
M2C_UNK configure_view_projection_state(void *, f32, f32);
M2C_UNK dispatch_registered_resource_format();
M2C_UNK fill_default_view_projection_parameters();
M2C_UNK pop_vu_register_states();
M2C_UNK push_vu_register_state();
s32 register_tcb();
M2C_UNK release_file_request();
M2C_UNK relocate_resource_graph();
M2C_UNK transform_four_vectors_with_two_global_matrices();
extern M2C_UNK D_002E5480[];
extern M2C_UNK D_002E5490[];
extern M2C_UNK D_0046F510[];
extern M2C_UNK D_0046F530[];
extern M2C_UNK D_003F0800[];
extern u8 *D_00470948;
extern void FUN_002e6420();
typedef struct { s16 v; u8 pad[10]; } Ent12;
void FUN_002e6590(u8 *arg0)
{
 u8 sp50[0x60];
 M2C_UNK *var_v1;
 u8 *temp_s1;
 u8 *temp_s0;
 temp_s0 = *(u8 **)(arg0 + 0x30);
 temp_s1 = D_00470948;
 *(f32 *)(*(u8 **)(temp_s0 + 0x28) + 0x5C) = *(f32 *)(temp_s0 + 0x2C);
 append_render_queue_record(*(u8 **)(temp_s0 + 0x28));
 if (*(s16 *)(*(u8 **)(temp_s1 + 4) + 4) == 3) {
 *(s32 *)(temp_s0 + 0) = *(s32 *)(*(u8 **)(temp_s1 + 0) + 0x54);
 *(s32 *)(*(u8 **)(temp_s1 + 0) + 0x54) = 0;
 release_file_request(*(u8 **)(temp_s1 + 0), 0);
 *(u8 **)(temp_s1 + 0) = 0;
 *(s32 *)(temp_s0 + 4) = *(s32 *)(*(u8 **)(temp_s1 + 4) + 0x54);
 *(s32 *)(*(u8 **)(temp_s1 + 4) + 0x54) = 0;
 release_file_request(*(u8 **)(temp_s1 + 4), 0);
 *(u8 **)(temp_s1 + 4) = 0;
 relocate_resource_graph(*(s32 *)(temp_s0 + 0));
 dispatch_registered_resource_format(*(s32 *)(temp_s0 + 4));
 if (*(u16 *)(temp_s0 + 0xD0) & 0x80) {
 FUN_0028df20();
 FUN_0028dfc0(6, 0, 0, 0, 0, 0, 0, 0, (s64)0x1F);
 }
 *(s32 *)(temp_s1 + 0xC) = register_tcb(D_002E5490, 0, 0x1001, 8, 2, D_0046F510);
 *(s32 *)(temp_s1 + 0x10) = register_tcb(D_002E5480, 0, 0x3000, 8, 2, D_0046F530);
 FUN_002e5170(temp_s0);
 *(s32 *)(temp_s0 + 0x10C) = 0x42480000;
 *(s16 *)(temp_s0 + 0xF0) = ((Ent12 *)(temp_s0 + 0x38))[*(u8 *)(temp_s0 + 0xF2)].v;
 push_vu_register_state(D_003F0800);
 fill_default_view_projection_parameters(sp50);
 FUN_00131d00(sp50, 0, 0.0f, 0.0f);
 configure_view_projection_state(sp50, 0.0f, 0.0f);
 transform_four_vectors_with_two_global_matrices(0);
 pop_vu_register_states(1);
 var_v1 = &FUN_002e6420;
 if (&FUN_002e6420 == (void *)0) var_v1 = 0;
 *(M2C_UNK **)(arg0 + 0x1C) = var_v1;
 }
}
