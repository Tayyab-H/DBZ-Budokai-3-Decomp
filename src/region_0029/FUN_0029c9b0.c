#include "m2c_prelude.h"

typedef struct { u64 a, b; } Q16;
s32 FUN_0022bf80(s32);
void FUN_0028ee90(void *, void *, void *, void *, Q16 *, s32, s32, s32);
extern Q16 D_00454110;
extern u8 *D_004708BC;
extern void FUN_0029c730();

void FUN_0029c9b0(void *arg0)
{
  Q16 sp20;
  void *v;
  sp20 = D_00454110;
  if (FUN_0022bf80(*(s32 *)(D_004708BC + 0x6C)) == 0xFF)
  {
    FUN_0028ee90(D_004708BC + 0x10, D_004708BC + 0x64, D_004708BC + 0x68, D_004708BC + 0x6C, &sp20, 0x8000, 0x10000, 0x200000);
    v = &FUN_0029c730;
    if (v == 0) v = 0;
    *(void **)((u8 *)arg0 + 0x1C) = v;
  }
}
