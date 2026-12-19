#include "m2c_prelude.h"

s32 rand_00126b88();
void send_scaled_value_sif_rpc_operation_0x1d(s32, float);
extern u8 *D_004707A0;
extern s32 D_004707A4;
extern s32 D_004707A8;
extern s32 D_004707B4;
extern s32 D_004707B8;
extern void fade_increment_tick();

void begin_fade_increment(s32 arg0, s32 arg1)
{
  s32 var_a0;
  void *callback;
  u8 *task;
  var_a0 = arg0;
  if (var_a0 == 0xB)
  {
    var_a0 = (rand_00126b88() & 7) + 1;
  }
  if (var_a0 != (-1))
  {
    D_004707A4 = var_a0;
  }
  D_004707B4 = 0;
  if (arg1 != 0)
  {
    D_004707B8 = arg1;
  }
  D_004707A8 = 0x3F800000;
  task = D_004707A0;
  callback = (&fade_increment_tick == (void *)0) ? (void *)0 : (void *)&fade_increment_tick;
  *(void **)(task + 0x1C) = callback;
  if (D_004707A4 != 0)
  {
    send_scaled_value_sif_rpc_operation_0x1d(0, 0.0f);
  }
}


