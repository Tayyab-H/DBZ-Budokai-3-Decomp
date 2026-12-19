#include "m2c_prelude.h"

M2C_UNK refresh_character_slot_resource_state();
M2C_UNK update_character_resource_component_bindings();
extern s32 D_00470570;

s32 refresh_character_render_slot_for_peer_from_command(void *arg0, u8 *arg1)
{
  s32 new_var2;
  short off;
  u8 *temp_a0;
  s32 new_var[2];
  s32 temp_s2;
  u8 *temp_v1;
  off = 0x8934;
  temp_v1 = *((u8 **) (((s8 *) arg1) + 0x2C));
  new_var[0] = *((s32 *) (((s8 *) temp_v1) + 4));
  temp_s2 = *((s32 *) (((s8 *) temp_v1) + 0));
  new_var2 = 1 - new_var[0];
  new_var[1] = new_var[0] * 4;
  refresh_character_slot_resource_state(*((s32 *) (((s8 *) (new_var[1] + D_00470570)) + 0x8934)), temp_s2);
  temp_a0 = (unsigned char *) D_00470570 + (u16) 0x8934;
  update_character_resource_component_bindings(*((s32 *) (temp_a0 + new_var[1])), temp_s2, *((s32 *) (temp_a0 + (new_var2 * 4))));
  return 1;
}



