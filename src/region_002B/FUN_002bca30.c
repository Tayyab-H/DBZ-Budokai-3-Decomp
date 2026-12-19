#include "m2c_prelude.h"

s32 FUN_0022bf80(s32);
void FUN_0028eb90(s32, float, float);
typedef struct { s32 a[4]; } Q;
void FUN_0028ee90(void *, void *, void *, void *, Q *, s32, s32, s32);
extern Q D_00455DC0;
extern u8 *D_00470910;
extern void FUN_002bc920();

void FUN_002bca30(u8 *arg0)
{
  Q sp20;
  void *v;
  sp20 = D_00455DC0;
  if (FUN_0022bf80(*(s32 *)(D_00470910 + 0x1CC)) == 0xFF)
  {
    FUN_0028ee90(D_00470910 + 0x38, D_00470910 + 0x14C, D_00470910 + 0x158, D_00470910 + 0x168, &sp20, *(s32 *)(D_00470910 + 0x274), *(s32 *)(D_00470910 + 0x278), 0x600000);
    FUN_0028eb90(*(s32 *)(D_00470910 + 0xBC), (float)*(s32 *)(D_00470910 + 0x404), 0.0f);
    v = FUN_002bc920;
    if (v == 0) v = 0;
    *(void **)(arg0 + 0x1C) = v;
  }
}
