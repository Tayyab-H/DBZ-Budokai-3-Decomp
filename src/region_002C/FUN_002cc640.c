#include "m2c_prelude.h"

void memset_001258f8(void *, s32, s32);
void register_tcb(void *, s32, s32, s32, s32, void *);
extern void FUN_002cbf50();
extern u8 D_0046EFC8[];
extern u8 D_0046EFD8[];
extern void (*D_004564A0[])(void *);
extern u8 *D_00470570;
typedef struct { s32 pad0[2]; s32 state; s32 pad1[3]; s32 x18; f32 x1C; u8 x20[16]; } Obj;
extern Obj *D_0047091C;
extern void FUN_002cbf60();

void FUN_002cc640(void)
{
  Obj *o;
  if (D_0047091C != 0)
  {
    memset_001258f8(D_0047091C->x20, 0, 0x10);
    register_tcb(FUN_002cbf60, 0, 0x4200, 0x20, 0x400002, D_0046EFC8);
    register_tcb(FUN_002cbf50, 0, 0x3B00, 0x20, 0x400008, D_0046EFD8);
    o = D_0047091C;
    if (o != 0)
    {
      o->state = 0;
      o->x1C = -*(f32 *)(D_00470570 + 0x88F0);
      o->x18 = 0;
      D_004564A0[o->state](o);
    }
  }
}
