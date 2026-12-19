#include "m2c_prelude.h"

M2C_UNK advance_effect_render_track();
M2C_UNK advance_effect_timeline_track();
M2C_UNK install_character_transform_resource_context();

void cleanup_script_global_action_context(void *arg0)
{
  void *temp_s0;
  s8 *new_var;
  temp_s0 = *((void **) (((s8 *) arg0) + 0x10));
  new_var = (s8 *) temp_s0;
  if ((*((s32 *) (new_var + 0xC))) != 0)
  {
    advance_effect_timeline_track(temp_s0);
  }
  if ((*((s32 **) (new_var + 8))) != ((void *) 0))
  {
    advance_effect_render_track(temp_s0);
    install_character_transform_resource_context(*(*((s32 **) (((s8 *) temp_s0) + 8))));
  }
}

