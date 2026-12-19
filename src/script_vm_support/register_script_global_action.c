#include "m2c_prelude.h"

s32 get_context_record_by_index();
M2C_UNK memset_001258f8();
u8 * register_priority_ordered_record();
extern M2C_UNK D_0046F258[];
extern void render_global_scene_action();
extern void cleanup_script_global_action_context();

void register_script_global_action(void)
{
  s32 temp_a3;
  u8 *temp_v0;
  temp_v0 = register_priority_ordered_record(0x84000000, &(*D_0046F258), get_context_record_by_index(0, 0), &render_global_scene_action, &cleanup_script_global_action_context);
  temp_a3 = *((s32 *) (((s8 *) temp_v0) + 0x20));
  *((s32 *) (((s8 *) temp_v0) + 0x20)) = (s32) (temp_a3 & (~0x100));
  *((s32 *) (((s8 *) temp_v0) + 0x20)) = (s32) ((*((s32 *) (((s8 *) temp_v0) + 0x20))) | 0x100);
  memset_001258f8(temp_v0 + 0x30, 0, 0x80, temp_a3);
}

