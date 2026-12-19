#include "m2c_prelude.h"

M2C_UNK FUN_001a8840();
M2C_UNK FUN_001a88b0();
M2C_UNK FUN_001e9d10();
M2C_UNK FUN_001e9d70();
M2C_UNK FUN_001e9e20();
M2C_UNK FUN_00215ae0();
M2C_UNK FUN_00215b20();
M2C_UNK FUN_0021ca20();
M2C_UNK FUN_0021ccf0();
M2C_UNK FUN_002cc4e0();
M2C_UNK FUN_002cc610();
M2C_UNK clear_scene_resource_context();
M2C_UNK dispatch_character_action_callback();
M2C_UNK initialize_shared_render_vector_state();
M2C_UNK memset_001258f8();
M2C_UNK prepare_dual_context_records();
M2C_UNK release_active_character_render_component_requests();
M2C_UNK release_character_light_scene_owners();
M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK reset_character_audio_resource_requests();
M2C_UNK reset_character_audio_route_gains();
M2C_UNK retire_background_render_tasks();
M2C_UNK retire_character_audio_stop_check_task();
M2C_UNK retire_lighting_main_task_records();
M2C_UNK retire_tcb_records_by_masks();
M2C_UNK set_gs_display_output_option();
M2C_UNK teardown_character_render_records();
M2C_UNK thunk_FUN_00236110();
M2C_UNK thunk_FUN_002361e0();
extern u8 *D_00470570;
extern M2C_UNK D_00495B70[];

void FUN_001b0ec0(void)
{
  s32 temp_a0;
  s8 *new_var2;
  s32 temp_a0_2;
  s8 *new_var;
  s32 *new_var4;
  u8 *temp_s0;
  s8 *temp_s0_2;
  s8 *new_var3;
  if (D_00470570 != ((void *) 0))
  {
    dispatch_character_action_callback(4, 0);
    teardown_character_render_records();
    FUN_001a88b0();
    retire_lighting_main_task_records();
    retire_background_render_tasks();
    FUN_0021ca20();
    FUN_001e9e20();
    retire_character_audio_stop_check_task();
    FUN_00215b20();
    thunk_FUN_002361e0();
    FUN_002cc610();
    retire_tcb_records_by_masks(0x20, 0x80000000, 1);
    release_active_character_render_component_requests();
    FUN_001a8840();
    release_character_light_scene_owners();
    clear_scene_resource_context();
    FUN_0021ccf0();
    FUN_001e9d70();
    FUN_00215ae0();
    thunk_FUN_00236110();
    FUN_002cc4e0();
    temp_s0 = D_00470570 + 0x810;
    new_var3 = (s8 *) temp_s0;
    new_var4 = (s32 *) (((s8 *) D_00470570) + 0x810);
    new_var2 = new_var3;
    if ((*new_var4) != 0)
    {
      release_file_work_reference(*((s32 *) (((s8 *) temp_s0) + 0x1C)));
      *((s32 *) (new_var3 + 0x1C)) = 0;
      *new_var4 = 0;
    }
    else
    {
      temp_a0 = *((s32 *) (new_var2 + 0x1C));
      if (temp_a0 != 0)
      {
        release_file_request(temp_a0, 0);
        *((s32 *) (new_var2 + 0x1C)) = 0;
      }
    }
    temp_s0_2 = D_00470570;
    new_var = (s8 *) temp_s0_2;
    if ((*((s32 *) (new_var + 0x8AA0))) != 0)
    {
      release_file_work_reference(*((s32 *) (new_var + 0x8AA4)));
      *((s32 *) (new_var + 0x8AA4)) = 0;
      *((s32 *) (new_var + 0x8AA0)) = 0;
    }
    else
    {
      temp_a0_2 = *((s32 *) (new_var + 0x8AA4));
      if (temp_a0_2 != 0)
      {
        release_file_request(temp_a0_2, 0);
        *((s32 *) (new_var + 0x8AA4)) = 0;
      }
    }
    initialize_shared_render_vector_state();
    FUN_001e9d10();
    reset_character_audio_resource_requests(1);
    reset_character_audio_route_gains(1);
    prepare_dual_context_records(2);
    memset_001258f8(&(*D_00495B70), 0, 0x8AC0);
    D_00470570 = (void *) 0;
    set_gs_display_output_option(1);
  }
}

