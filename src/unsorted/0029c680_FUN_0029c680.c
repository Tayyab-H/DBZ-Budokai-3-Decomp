#include "m2c_prelude.h"

typedef struct { s32 a, b, c, d; } Quad;
s32 FUN_0022bf80(s32);
void FUN_0028ebb0(s32, s32, s32, s32);
void FUN_0028ee90(void *, void *, void *, void *, Quad *, s32, s32, s32);
extern Quad D_00454150;
extern u8 *D_004708BC;
extern void FUN_0029c2e0();

typedef struct { u8 pad[0x1C]; void *f1C; } Obj;
void FUN_0029c680(Obj *arg0)
{
  Quad sp20;
  void *var_v1;
  sp20 = D_00454150;
  if (FUN_0022bf80(*((s32 *) (D_004708BC + 0x74))) != 0xFF)
  {
    return;
  }
  {
    FUN_0028ee90(D_004708BC + 0x10, D_004708BC + 0x64, D_004708BC + 0x68, D_004708BC + 0x6C, &sp20, 0x8000, 0x10000, 0x200000);
    FUN_0028ebb0(*((s32 *) (D_004708BC + 0x34)), 0, *((s32 *) (D_004708BC + 0x64)), (*((s32 *) (D_004708BC + 0xB0))) + 0xF);
    var_v1 = &FUN_0029c2e0;
    if (var_v1 == 0)
    {
      var_v1 = 0;
    }
    arg0->f1C = var_v1;
  }
}

