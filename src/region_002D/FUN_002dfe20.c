#include "m2c_prelude.h"

M2C_UNK FUN_002dfbc0();
extern s8 D_004703F4;
extern u8 *D_00470934;
typedef struct tcb_record tcb_record;
typedef void (*MenuTaskStep)(tcb_record *);
extern void FUN_002dfdf0(tcb_record *);

void FUN_002dfe20(u8 *arg0)
{
  MenuTaskStep var_v1;
  unsigned int new_var;
  f32 temp_f1;
  f32 var_f2;
  u8 *temp_s0;
  temp_s0 = D_00470934;
  FUN_002dfbc0();
  if (D_004703F4 != 3)
  {
    var_f2 = 1.0f;
  }
  else
  {
    var_f2 = 1.2f;
  }
  temp_f1 = (*((f32 *) (((s8 *) temp_s0) + 0x388))) + var_f2;
  *((f32 *) (((s8 *) temp_s0) + 0x388)) = (*((f32 *) (((s8 *) temp_s0) + 0x388))) + var_f2;
  new_var = 0x388;
  if (!(temp_f1 < 60.0f))
  {
    var_v1 = &FUN_002dfdf0;
    *((f32 *) (((s8 *) temp_s0) + new_var)) = 0.0f;
    *((MenuTaskStep *) (((s8 *) arg0) + 0x1C)) = (&FUN_002dfdf0 == 0) ? 0 : var_v1;
  }
}
