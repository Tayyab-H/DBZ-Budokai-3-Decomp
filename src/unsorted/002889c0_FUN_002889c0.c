#include "m2c_prelude.h"

s32 FUN_001a2270(s32, s32, void *, s32);
void FUN_00288870(s32);
extern s32 D_0028DDF0[];
extern s32 D_0046B960[];
extern s32 D_0047084C;
extern s32 D_00470858;
extern void (*D_00470894)();
typedef struct { s32 v; s32 pad[15]; } E64;
extern E64 D_00492E48[];
extern void FUN_0028c3e0();
extern void FUN_0028c580();

typedef struct { u8 pad[0x10]; s32 size; u16 flags; u8 pad2[0x2A]; } Item;

void FUN_002889c0(u8 *arg0, Item *arg1, s32 arg2)
{
  s32 i;
  s32 *p;
  s32 n = 0x6B;
  for (i = 0; i < arg2; i++, arg1++)
  {
    n -= ((u32) (arg1->size + 0x3FF)) >> 10;
    if (arg1->flags & 0x20)
    {
      n -= 1;
    }
  }

  if (D_00492E48[D_0047084C].v >= n)
  {
    if (FUN_001a2270(D_0047084C, 0, D_0046B960, n) != 0)
    {
      FUN_00288870(0x13);
      p = D_0028DDF0;
      *((s32 **)(arg0 + 0x1C)) = p == 0 ? 0 : p;
      D_00470858 = 3;
      D_00470894 = FUN_0028c580;
      return;
    }
    FUN_00288870(0x11);
    p = D_0028DDF0;
    *((s32 **)(arg0 + 0x1C)) = p == 0 ? 0 : p;
    D_00470894 = FUN_0028c3e0;
    return;
  }
  FUN_00288870(0xF);
  p = D_0028DDF0;
  *((s32 **)(arg0 + 0x1C)) = p == 0 ? 0 : p;
  D_00470894 = FUN_0028c580;
}


