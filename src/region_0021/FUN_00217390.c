#include "m2c_prelude.h"

void FUN_0020d780(void *);
void FUN_00215230(s32, s32);
void memset_001258f8(void *, s32, s32);
s32 register_tcb(void *, s32, s32, s32, s32, void *);
void retire_tcb_record(s32);
extern void (*D_00469CC4[])(void *);
extern void (*D_00469CCC[])(void *);
extern s32 D_00469CD8[];
extern u8 *D_0046FDD0;
extern void FUN_00216880();

typedef struct { s32 pad0; void *p4; s32 pad8; s32 state; u8 padc[0x10]; s16 a20; s16 a22; s16 a24; } Obj;

void FUN_00217390(Obj *arg0)
{
  u8 sp30[16];
  s32 t;
  switch (arg0->state)
  {
    case 1:
      FUN_0020d780(sp30);
      arg0->p4 = sp30;
      arg0->a22 = 0;
      arg0->a20 = 0xF;
      arg0->a24 = 0;
      D_00469CC4[0](arg0);
      t = register_tcb(FUN_00216880, 0, 0x5A00, 0x400, 0x40002, D_00469CD8);
      if (t != 0)
      {
        memset_001258f8((void *)(t + 0x30), 0, 0x10);
        *(s32 *)(D_0046FDD0 + 0x1A8) = t;
        *(s32 *)(D_0046FDD0 + 0x1AC) = 0x42C80000;
      }
      arg0->a22 = 0;
      arg0->a20 = 0x10;
      arg0->a24 = 0;
      D_00469CCC[0](arg0);
      break;
    case 2:
      t = *(s32 *)(D_0046FDD0 + 0x1A8);
      if (t != 0)
      {
        retire_tcb_record(t);
        *(s32 *)(D_0046FDD0 + 0x1A8) = 0;
      }
      FUN_00215230(-1, 0x400);
      break;
  }
}
