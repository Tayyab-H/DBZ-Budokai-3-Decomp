#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of FUN_00146fb0 (.L001470A8.1). */

M2C_UNK CancelWakeupThread_0010a1b0();
M2C_UNK SleepThread_0010a180();
M2C_UNK forward_dispatch_registered_callback_group_5();
M2C_UNK reset_ee_dma_queue_state();
M2C_UNK run_adxps2_worker_iteration();
M2C_UNK sceGsSyncPath_00100e78();
M2C_UNK service_sound_rpc_transfer();
extern f32 D_004703BC;
extern f32 D_004703C0;
extern s32 D_004703C8;
extern s32 D_004703CC;
extern s8 D_004703E8;
extern s8 D_004703EC;
extern s32 D_004703F0;
extern s32 D_004704B0[2];

void FUN_00146fb0(void)
{
  s32 var_a2;
  loop_1:
  D_004703E8 = 1;

  if (D_004703C8 != 0)
  {
    run_adxps2_worker_iteration();
  }
  else
  {
    CancelWakeupThread_0010a1b0(D_004703CC);
    SleepThread_0010a180();
  }
  if (D_004703E8 != 0)
  {
    service_sound_rpc_transfer();
    if (D_004703C8 != 0)
    {
      forward_dispatch_registered_callback_group_5();
    }
    goto loop_1;
  }
  if (D_004703EC != 0)
  {
    D_004703EC = 0;
    goto loop_1;
  }
  D_004703C0 = (f32) D_004703F0 * D_004703BC;
  D_004703F0 = 0;
  reset_ee_dma_queue_state(0);
  reset_ee_dma_queue_state(1);
  sceGsSyncPath_00100e78(0, 0);
  for (var_a2 = 0; var_a2 < 2; var_a2++)
    D_004704B0[var_a2] = -1;

}

