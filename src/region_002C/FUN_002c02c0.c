#include "m2c_prelude.h"

void FUN_00133b50(s32, s32);
void FUN_002bffd0(void *, s32);
extern void FUN_002c03b0();
extern void FUN_002c0220();

typedef struct {
  u8 pad0[0xC];
  s32 unkC;
  s32 unk10;
  s32 unk14;
  f32 unk18;
  f32 unk1C;
} Sub;

void FUN_002c02c0(u8 *arg0)
{
  Sub *s = (Sub *) (arg0 + 0x30);
  void (*f)();
  if (!((*((u16 *) (arg0 + 0x3A))) & 1))
  {
    FUN_00133b50(0, 0);
  }
  s->unk18 = s->unk18 - s->unk1C;
  if (s->unk18 < 0.0f)
  {
    s->unk18 = 0.0f;
  }
  FUN_002bffd0(s, 0);
  FUN_002bffd0(s, 1);
  if (s->unk18 <= 0.0f)
  {
    s->unk18 = 1.0f;
    s->unk14 = s->unk10;
    if (s->unkC == (-1))
    {
      *(void **)(arg0 + 0x1C) = FUN_002c03b0 == 0 ? 0 : (void *)FUN_002c03b0;
    }
    else
    {
      *(void **)(arg0 + 0x1C) = FUN_002c0220 == 0 ? 0 : (void *)FUN_002c0220;
    }
  }
}
