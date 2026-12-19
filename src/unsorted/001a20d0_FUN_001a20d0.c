#include "m2c_prelude.h"

s32 FUN_0011ad30(s32, s32);
extern s32 D_004704E8;
extern s32 D_004704EC;
extern s32 D_004704F0;
extern s32 D_004704F4;
extern s32 D_004704F8;
extern s32 D_004704FC;
extern void (*D_0047055C)();
extern void FUN_001a2990();

s32 FUN_001a20d0(s32 arg0, s32 arg1)
{
  s32 card_result = FUN_0011ad30(arg0, arg1);
  if (card_result == 0)
  {
    D_004704E8 = arg0;
    D_004704EC = arg1;
    D_004704F0 = 0x10;
    D_004704F4 = 0x10;
    D_004704F8 = 1;
    D_004704FC = 0;
    D_0047055C = FUN_001a2990;
  }
  return card_result;
}
