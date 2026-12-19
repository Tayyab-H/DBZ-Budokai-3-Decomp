#include "m2c_prelude.h"

M2C_UNK FUN_00209c50();
M2C_UNK FUN_00209d20();
M2C_UNK FUN_0020ccf0();
M2C_UNK dispatch_descriptor_record_phase_callbacks();
s32 find_motion_factory_entry();
M2C_UNK pop_vu_register_states();
M2C_UNK push_vu_register_state();
M2C_UNK save_vu_matrix_and_load_optional();
M2C_UNK set_descriptor_context_pointer();
M2C_UNK set_resource_translation_context();
M2C_UNK transform_vectors_with_vu_matrix();
extern s32 D_00470238;
extern s32 D_00470570;

void FUN_00211bd0(u8 *arg0)
{
  s32 sp60[16];
  u8 *new_var;
  s32 sp40[8];
  s16 temp_a2;
  u8 *temp_s0_3;
  u8 *temp_s1_2;
  s32 temp_s0;
  temp_a2 = *((s16 *) (arg0 + 0x1C));
  new_var = (u8 *) ((D_00470570 + (temp_a2 * 0x2020)) + 0x830);
  temp_s1_2 = new_var;
  temp_s0_3 = arg0 + 0x20;
  FUN_0020ccf0(*((s16 *) (arg0 + 0x5C)), sp40, temp_a2);
  if ((*((s16 *) (temp_s0_3 + 0x4C))) != 0)
  {
    temp_s0 = find_motion_factory_entry(*((s32 *) ((*((u8 **) ((*((u8 **) (temp_s1_2 + 0x1354))) + 0xB88))) + 4)), sp40);
    temp_s1_2 = *((u8 **) (temp_s1_2 + 0x1354));
    save_vu_matrix_and_load_optional(temp_s1_2);
    transform_vectors_with_vu_matrix((*((s32 *) ((*((u8 **) (temp_s1_2 + 0xB88))) + 0x408))) + (temp_s0 << 6));
    {
      u8 *vu_ptr0 = (u8 *) sp60;
      /* VU0 macro code */
asm {
sqc2 vf28, 0(vu_ptr0)
sqc2 vf29, 0x10(vu_ptr0)
sqc2 vf30, 0x20(vu_ptr0)
sqc2 vf31, 0x30(vu_ptr0)
vmove.xyzw vf28, vf24
vmove.xyzw vf29, vf25
vmove.xyzw vf30, vf26
vmove.xyzw vf31, vf27
}
    }
  }
  else
  {
    temp_s0 = find_motion_factory_entry(*((s32 *) ((*((u8 **) (temp_s1_2 + 0xB88))) + 4)), sp40);
    save_vu_matrix_and_load_optional(temp_s1_2);
    transform_vectors_with_vu_matrix((*((s32 *) ((*((u8 **) (temp_s1_2 + 0xB88))) + 0x408))) + (temp_s0 << 6));
    {
      u8 *vu_ptr0 = (u8 *) sp60;
      /* VU0 macro code */
asm {
sqc2 vf28, 0(vu_ptr0)
sqc2 vf29, 0x10(vu_ptr0)
sqc2 vf30, 0x20(vu_ptr0)
sqc2 vf31, 0x30(vu_ptr0)
vmove.xyzw vf28, vf24
vmove.xyzw vf29, vf25
vmove.xyzw vf30, vf26
vmove.xyzw vf31, vf27
}
    }
  }
  if ((*((s32 *) (arg0 + 0x10))) != 0)
  {
    s32 temp_a0;
    D_00470238 = 0;
    temp_a0 = *((s32 *) (arg0 + 0x40));
    temp_s0_3 = arg0 + 0x20;
    if (temp_a0 != 0)
    {
      set_resource_translation_context(temp_a0, *((s32 *) (temp_s0_3 + 0x28)));
    }
    temp_a0 = *((s32 *) (temp_s0_3 + 0x24));
    if (temp_a0 != 0)
    {
      set_descriptor_context_pointer(temp_a0);
    }
    push_vu_register_state(D_00470570 + 0x60);
    transform_vectors_with_vu_matrix(sp60);
    FUN_00209d20(0);
    {
      u8 *vu_ptr0 = (u8 *) sp60;
      /* VU0 macro code */
asm {
lqc2 vf28, 0(vu_ptr0)
lqc2 vf29, 0x10(vu_ptr0)
lqc2 vf30, 0x20(vu_ptr0)
lqc2 vf31, 0x30(vu_ptr0)
}
    }
    dispatch_descriptor_record_phase_callbacks(*((s32 *) (arg0 + 0x10)));
    pop_vu_register_states(1);
    FUN_00209c50();
  }
}


