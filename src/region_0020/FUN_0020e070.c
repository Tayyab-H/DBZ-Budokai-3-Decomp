#include "m2c_prelude.h"

M2C_UNK install_character_transform_resource_context();
M2C_UNK pop_vu_register_states();
M2C_UNK push_vu_register_state();
M2C_UNK save_vu_matrix_and_load_optional();
extern M2C_UNK D_00568C90[];

void FUN_0020e070(s32 arg0, s32 arg1)
{
  u8 *temp_s1;
  u8 *temp_v0;
  s8 *new_var;
  temp_s1 = (new_var = &(*D_00568C90)) + (arg0 * 0x2140);
  if ((*((u8 **) (((s8 *) temp_s1) + 0x9C))) != ((void *) 0))
  {
    push_vu_register_state(0, arg0 * 0x84);
    new_var = (s8 *) temp_s1;
    install_character_transform_resource_context(*((u8 **) (new_var + 0x9C)));
    temp_v0 = *((u8 **) (new_var + 0x9C));
    save_vu_matrix_and_load_optional((*((s32 *) (((s8 *) temp_v0) + 0x408))) + ((*((s32 *) (((s8 *) temp_v0) + 0x40C))) << 6));
    /* VU0 macro code */
asm {
sqc2 vf31, 0(arg1)
lqc2 vf1, 0(arg1)
lqc2 vf2, 0(temp_s1)
vadd.xyz vf1, vf1, vf2
sqc2 vf1, 0(arg1)
vmove.xyzw vf28, vf24
vmove.xyzw vf29, vf25
vmove.xyzw vf30, vf26
vmove.xyzw vf31, vf27
}
    pop_vu_register_states(1);
  }
}

