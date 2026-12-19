#include "m2c_prelude.h"

s32 FUN_0022bf80();
M2C_UNK FUN_00291bf0();
extern s32 D_005AA5F8[];
extern u8 *D_005AA604[];
#define D_005AA604 (D_005AA604[0])
extern u32 D_005AA664[];
extern s32 D_005AB340[];
extern void FUN_00293e80();

void update_hyper_control_transition_timer_and_gate(u8 *arg0)
{
  M2C_UNK *var_v1;
  *((u32 *) (((s8 *) D_005AA604) + 0x11D0)) = (s32) (*((u16 *) (((s8 *) D_005AA604) + 0x11D0)));
  *D_005AA664 = *(u16 *)D_005AA664;
  *D_005AA664 = (u16) (short) (((s32) (*(s16 *)D_005AA664) * 0xF) >> 4);
  FUN_00291bf0();
  if (FUN_0022bf80(*D_005AA5F8) == 0xFF)
  {
    var_v1 = &FUN_00293e80;
    *D_005AB340 = 0;
    if ((&FUN_00293e80) == ((void *) 0))
    {
      var_v1 = (void *) 0;
    }
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1;
  }
}

