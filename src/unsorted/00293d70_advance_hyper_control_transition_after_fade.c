#include "m2c_prelude.h"

M2C_UNK FUN_00291bf0();
M2C_UNK FUN_0029aac0();
M2C_UNK FUN_0029ae60();
extern s32 D_005AA5A4[];
extern u8 *D_005AA604[];
extern s32 D_005AA630[];
extern s32 D_005AA664[];
extern void FUN_00295300();

typedef struct { char pad[0x1C]; void (*fn)(); } Obj;
void advance_hyper_control_transition_after_fade(Obj *arg0)
{
  void (*var_v1)();
  short new_var;
  *((u32 *) (D_005AA604[0] + 0x11D0)) = *((u16 *) (D_005AA604[0] + 0x11D0));
  *D_005AA664 = *((u16 *) D_005AA664);
  new_var = ((s32) ((*((s16 *) D_005AA664)) * 0xF)) >> 4;
  *D_005AA664 = (u16) new_var;
  FUN_00291bf0();
  if ((*D_005AA5A4) == 0)
  {
    switch (*D_005AA630)
    {
      case 0:
        break;

      case 1:
        FUN_0029ae60(0x9100, 0x20000, 0);
        FUN_0029aac0(0x9110, 0x20000, -1);
        break;

      case 2:
        FUN_0029ae60(0x9100, 0x20000, 1);
        FUN_0029aac0(0x9110, 0x20000, -1);
        break;

    }

    var_v1 = &FUN_00295300;
    arg0->fn = (var_v1 == 0) ? 0 : var_v1;
  }
}



