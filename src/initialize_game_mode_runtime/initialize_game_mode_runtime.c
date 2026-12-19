#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of initialize_game_mode_runtime (.L001EAC08). */

M2C_UNK FUN_00143e70();
M2C_UNK FUN_00146fb0();
M2C_UNK FUN_001a3610();
M2C_UNK FUN_001b0e40();
M2C_UNK FUN_0020a230();
M2C_UNK FUN_0025c780();
M2C_UNK FUN_00264ee0();
M2C_UNK FUN_00264fb0();
M2C_UNK FUN_00267c40();
M2C_UNK FUN_00267d60();
M2C_UNK FUN_0026e2f0();
M2C_UNK FUN_00280470();
M2C_UNK FUN_00298e60();
M2C_UNK FUN_002a8fc0();
M2C_UNK FUN_002e8470();
M2C_UNK FUN_002e84e0();
M2C_UNK FUN_002e92e0();
M2C_UNK FUN_002f54b0();
M2C_UNK FUN_00304e50();
M2C_UNK allocate_render_graph_pools();
M2C_UNK call_sif_rpc_operation_0x14();
M2C_UNK call_sif_rpc_operation_0x21();
M2C_UNK cleanup_audio_routes();
M2C_UNK clear_mode_runtime_pair_00470824_00470828();
M2C_UNK clear_mode_runtime_pair_0047097c_00470980();
M2C_UNK clear_mode_runtime_pair_and_scene_task();
M2C_UNK clear_mode_runtime_word_004707d4();
M2C_UNK clear_mode_runtime_word_004707d8_and_byte_004b4b62();
M2C_UNK clear_mode_runtime_word_004707dc();
M2C_UNK clear_mode_runtime_word_00470820();
M2C_UNK clear_mode_runtime_word_004708a4();
M2C_UNK clear_mode_runtime_word_004708b4();
M2C_UNK clear_mode_runtime_word_004708bc();
M2C_UNK clear_mode_runtime_word_00470908();
M2C_UNK clear_mode_runtime_word_00470910();
M2C_UNK clear_mode_runtime_word_00470914();
M2C_UNK clear_mode_runtime_word_00470934();
M2C_UNK clear_mode_runtime_word_0047093c();
M2C_UNK clear_mode_runtime_word_00470944();
M2C_UNK clear_mode_runtime_word_0047094c();
M2C_UNK clear_mode_runtime_word_00470950();
M2C_UNK clear_mode_runtime_word_00470984();
M2C_UNK clear_mode_runtime_word_00470998();
M2C_UNK clear_scene_effect_record_and_run_cleanup_hooks();
M2C_UNK clear_scene_transition_overlay_state();
M2C_UNK destroy_tcb_callback_slot_pool();
M2C_UNK empty_mode_runtime_hook_003107c0();
M2C_UNK initialize_character_motion_scale_tables();
M2C_UNK initialize_file_request_pools();
M2C_UNK initialize_mode_render_state();
M2C_UNK initialize_mode_runtime_and_clear_word_0047095c();
M2C_UNK initialize_pool_boundaries();
M2C_UNK initialize_tcb_callback_slot_pool();
M2C_UNK initialize_transform_record_pool();
M2C_UNK reset_audio_routes();
M2C_UNK reset_fade_controller();
M2C_UNK reset_sofdec_playback_slots();
M2C_UNK retire_tcb_records_by_priority();
M2C_UNK retire_tcb_records_for_active_callback_slots();
M2C_UNK set_mode_runtime_word_0047010c_minus_one_and_clear_0047090c();
M2C_UNK update_file_service();
extern f32 D_004703BC;
extern u8 *D_004705F0;
extern s32 D_004705FC;
extern s32 D_00470600;
extern s32 D_00470604;
extern s32 D_00470608;
extern s32 D_0047060C;
extern s32 D_00470610;
extern s32 D_00470614;
extern s32 D_00470618;
extern s32 D_0047061C;
extern s32 D_00470620;
extern s32 D_00470624;
extern s32 D_00470628;
extern s32 D_00470798;
extern s8 D_004B4B40[];
extern s8 D_004B4B41[];
extern s8 D_004B4B62[];
extern s8 D_004B4BB0[];
extern s8 D_004B4BB1[];
extern s8 D_004B4BE9[];
extern M2C_UNK D_004B4C00[];
extern M2C_UNK D_004B4C80[];
extern s64 D_004DFAE0[];
extern s32 D_004DFAE8[];
extern s32 D_004DFAEC[];
extern s8 D_004DFAF0[];
extern M2C_UNK D_004DFAF1[];
extern M2C_UNK D_004DFB19[];
extern M2C_UNK D_004E6560[];
extern M2C_UNK D_004E65E0[];
extern s64 D_00511440[];
extern s32 D_00511448[];
extern s32 D_0051144C[];
extern s8 D_00511450[];
extern M2C_UNK D_00511451[];
extern M2C_UNK D_00511479[];
extern s32 D_00511768[];
extern f32 D_0051D9A8[];
extern f32 D_0051D9AC[];
extern void continue_game_mode_dispatch_after_2e2210();
extern void dispatch_game_mode_5_transition_callback();
extern void handle_mode_0x04_transition();

void initialize_game_mode_runtime(s32 arg0)
{
  s8 *var_a1_2;
  s8 *var_a1_3;
  s8 **new_var2;
  s8 *var_a1_4;
  s8 *var_a2;
  s8 *var_a2_2;
  s8 *var_a2_3;
  s8 *var_a2_4;
  s8 *new_var3;
  u8 *callback_owner;
  s32 temp_v0;
  s128 copy0;
  s128 copy1;
  s8 byte0;
  s32 var_a0;
  s32 var_a0_2;
  s32 var_a0_3;
  s32 var_a0_4;
  s8 temp_v0_3;
  s8 *new_var;
  s8 temp_v0_4;
  clear_mode_runtime_word_00470950();
  D_0047060C = 0;
  D_00470610 = 0;
  D_00470614 = 0;
  clear_mode_runtime_word_0047094c();
  clear_mode_runtime_word_00470908();
  clear_mode_runtime_word_004707d4();
  clear_mode_runtime_word_004707d8_and_byte_004b4b62();
  clear_mode_runtime_word_004707dc();
  FUN_00280470();
  set_mode_runtime_word_0047010c_minus_one_and_clear_0047090c();
  clear_scene_effect_record_and_run_cleanup_hooks();
  clear_mode_runtime_word_00470984();
  empty_mode_runtime_hook_003107c0();
  D_00470628 = 0;
  initialize_mode_runtime_and_clear_word_0047095c();
  clear_mode_runtime_word_004708bc();
  FUN_00298e60();
  clear_mode_runtime_word_004708b4();
  clear_mode_runtime_word_004708a4();
  clear_mode_runtime_word_00470910();
  D_00470618 = 0;
  D_0047061C = 0;
  D_00470620 = 0;
  clear_mode_runtime_word_00470998();
  clear_mode_runtime_word_00470934();
  clear_scene_transition_overlay_state();
  FUN_0026e2f0();
  clear_mode_runtime_word_00470914();
  FUN_00304e50();
  D_00470624 = 0;
  FUN_002f54b0();
  FUN_002e92e0();
  clear_mode_runtime_word_0047093c();
  clear_mode_runtime_pair_and_scene_task();
  clear_mode_runtime_word_00470820();
  clear_mode_runtime_pair_00470824_00470828();
  clear_mode_runtime_word_00470944();
  initialize_character_motion_scale_tables();
  FUN_001b0e40();
  FUN_002a8fc0();
  clear_mode_runtime_pair_0047097c_00470980();
  {
    typedef struct 
    {
      s32 w[32];
    } Copy128;
    typedef struct 
    {
      s128 q[10982];
    } CopyBig;
    *((Copy128 *) D_004E6560) = *((Copy128 *) D_004B4C00);
    *((CopyBig *) D_004E65E0) = *((CopyBig *) D_004B4C80);
  }
  var_a2_3 = &(*D_004DFAF1);
  var_a1_3 = &(*D_00511451);
  var_a0_3 = 0x14;
  *D_00511440 = *D_004DFAE0;
  *D_00511448 = *D_004DFAE8;
  *D_0051144C = *D_004DFAEC;
  *D_00511450 = *D_004DFAF0;
  {
    typedef struct 
    {
      s8 b[40];
    } Copy40;
    *((Copy40 *) D_00511451) = *((Copy40 *) D_004DFAF1);
  }
  {
    typedef struct 
    {
      s8 b[608];
    } Copy608;
    *((Copy608 *) D_00511479) = *((Copy608 *) D_004DFB19);
  }
  reset_sofdec_playback_slots();
  FUN_001a3610(0);
  FUN_001a3610(1);
  cleanup_audio_routes(-1);
  call_sif_rpc_operation_0x14(0);
  FUN_00143e70(0, -1, 1);
  call_sif_rpc_operation_0x21(-1);
  reset_audio_routes();
  retire_tcb_records_for_active_callback_slots();
  retire_tcb_records_by_priority(0x1000, 0xEFFF, 0);
  FUN_0025c780(0);
  initialize_file_request_pools(0);
  if (D_00470798 > 0)
  {
    do
    {
      update_file_service();
      FUN_00146fb0();
    }
    while (D_00470798 > 0);
  }
  destroy_tcb_callback_slot_pool();
  initialize_pool_boundaries();
  initialize_transform_record_pool();
  initialize_mode_render_state();
  initialize_tcb_callback_slot_pool(2, 0x20, 0x80, 0x80, 0x80, 0x100, 1);
  FUN_0020a230();
  *D_0051D9A8 = D_004703BC;
  *D_0051D9AC = D_004703BC / 60.0f;
  allocate_render_graph_pools(0x200, 0x200, 0x20, 0x200);
  reset_fade_controller();
  *D_004B4BB1 = 0;
  D_00470608 = 0;
  D_00470600 = -1;
  D_00470604 = -1;
  D_004705FC = 0;
  *D_004B4BB0 = 0;
  switch (arg0)
  {
    case 1:
      *D_004B4BB0 = 0;
      FUN_002e84e0();
      *D_004B4BB0 = 0;
      FUN_002e8470();
      callback_owner = D_004705F0;
      *D_004B4B41 = 0;
      *D_004B4B40 = 1;
      new_var = &continue_game_mode_dispatch_after_2e2210;
      *D_00511768 = 0;
      if ((&continue_game_mode_dispatch_after_2e2210) == ((void *) 0))
    {
      new_var = (void *) 0;
    }
      block_26:
    *((M2C_UNK **) (callback_owner + 0x1C)) = new_var;

      return;

    case 4:
      *D_004B4BB0 = 0;
      FUN_00264fb0();
      *D_004B4BB0 = 0;
      FUN_00264ee0((s16) D_00470608);
      *D_004B4B41 = 0;
      callback_owner = D_004705F0;
      *D_004B4B40 = 4;
      new_var = &handle_mode_0x04_transition;
      *D_00511768 = 0;
      new_var = (&handle_mode_0x04_transition == 0) ? (s8 *) 0 : new_var;
      *((M2C_UNK **) (callback_owner + 0x1C)) = new_var;
      return;

    case 5:
      *D_004B4BB0 = 1;
      FUN_00267d60();
      *D_004B4BB0 = 0;
      FUN_00267c40(*D_004B4B62, *D_004B4BE9);
      *D_004B4B41 = 0;
      callback_owner = D_004705F0;
      *D_004B4B40 = 5;
      new_var = &dispatch_game_mode_5_transition_callback;
      *D_00511768 = 0;
      new_var = (&dispatch_game_mode_5_transition_callback == 0) ? (s8 *) 0 : new_var;
      *((M2C_UNK **) (callback_owner + 0x1C)) = new_var;

  }

}
















