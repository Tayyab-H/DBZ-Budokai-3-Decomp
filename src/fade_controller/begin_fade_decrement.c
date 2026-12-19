#include "m2c_prelude.h"

s32 rand_00126b88();
void send_scaled_value_sif_rpc_operation_0x1d(s32 arg0, float arg1);
extern void *D_004707A0;
extern s32 D_004707A4;
extern s32 D_004707A8;
extern s32 D_004707B4;
extern s32 D_004707B8;
extern void fade_decrement_tick();

void begin_fade_decrement(s32 arg0, s32 arg1)
{
  s32 var_a0;
  void *new_var;
  void *var_v1;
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
  var_v1 = &fade_decrement_tick;
  D_004707A8 = 0;
  new_var = D_004707A0;
  if ((&fade_decrement_tick) == ((void *) 0))
  {
    var_v1 = (void *) 0;
  }
  *((M2C_UNK **) (((s8 *) new_var) + 0x1C)) = var_v1;
  if (D_004707A4 != 0)
  {
    send_scaled_value_sif_rpc_operation_0x1d(0, 1.0f);
  }
}



