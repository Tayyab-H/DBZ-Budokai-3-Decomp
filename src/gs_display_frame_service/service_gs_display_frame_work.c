#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of service_gs_display_frame_work (.L00147198.1). */

M2C_UNK FUN_00183580();
M2C_UNK forward_dispatch_registered_callback_group_5();
M2C_UNK reset_ee_dma_queue_state();
M2C_UNK sceGsSyncPath_00100e78();
M2C_UNK service_sound_rpc_transfer();
M2C_UNK update_primary_sofdec_playback_slot();
extern f32 D_004703BC;
extern f32 D_004703C0;
extern s8 D_004703E8;
extern s8 D_004703EC;
extern s32 D_004703F0;
extern s32 D_004704B0[2];

void service_gs_display_frame_work(void)
{
  s32 var_a2;
  f32 tmp;
  loop_1:
  D_004703E8 = 1;

  FUN_00183580();
  if (D_004703E8 != 0)
  {
    service_sound_rpc_transfer();
    forward_dispatch_registered_callback_group_5();
    goto loop_1;
  }
  if (D_004703EC != 0)
  {
    D_004703EC = 0;
    goto loop_1;
  }
  update_primary_sofdec_playback_slot();
  tmp = (f32) D_004703F0;
  D_004703C0 = tmp * D_004703BC;
  D_004703F0 = 0;
  reset_ee_dma_queue_state(0);
  reset_ee_dma_queue_state(1);
  sceGsSyncPath_00100e78(0, 0);
  for (var_a2 = 0; var_a2 < 2; var_a2++)
  {
    D_004704B0[var_a2] = -1;
  }

}

