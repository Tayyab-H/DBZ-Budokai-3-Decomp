#include "m2c_prelude.h"
#include "chooser_tcb.h"

s8 FUN_0027dab0(void *);
void FUN_0027e120(u8 *);
extern u8 *FUN_0030d480(u8,u8,u8);
extern s8 D_0058F66A[];
extern void FUN_00308d50(tcb_record *);

void FUN_00308da0(u8 *arg0)
{
  ChooserFrame var_v1;
  u8 temp_a1;
  u8 *temp_s0;
  temp_s0 = arg0 + 0x30;
  if (FUN_0027dab0(*((u8 **) temp_s0)) >= 7)
  {
    FUN_0027e120(*((u8 **) temp_s0));
    *((u8 **) temp_s0) = 0;
    D_0058F66A[*((u8 *) (((s8 *) temp_s0) + 0xD))] = -2;
    temp_a1 = *((u8 *) (((s8 *) temp_s0) + 0x11));
    *((u8 **) (((s8 *) temp_s0) + 4)) = FUN_0030d480(*((u8 *) (((s8 *) temp_s0) + 0x12)), temp_a1, temp_a1);
    var_v1 = FUN_00308d50;
    if (&FUN_00308d50 == 0)
    {
      var_v1 = 0;
    }
    ((tcb_record *)arg0)->frame_callback = var_v1;
  }
}
