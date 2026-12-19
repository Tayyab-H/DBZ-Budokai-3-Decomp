#include "m2c_prelude.h"

void FUN_00224680(void *);
u32 FUN_002249b0(void);
void FUN_00224bb0(void *);
extern u8 *D_0046FDFC;
extern f32 D_00470710;
extern s32 D_0058BB30[];
extern s8 D_0058BB36[];
extern s32 D_0058BB38[];
typedef void (*TaskCallback)(u8 *);
extern void FUN_00222bf0(u8 *);
extern void FUN_0021f3a0(u8 *);

typedef struct {
  u8 *child;
  s32 x4;
  u8 pad8[2];
  s16 selector;
  u8 padc[0x10];
  f32 t1c;
  f32 t20;
  u8 pad24[4];
  s32 state;
  f32 t2c;
} S;

void FUN_00222280(u8 *arg0)
{
  u8 *g = D_0046FDFC;
  S *s = (S *) (arg0 + 0x30);
  f32 t;
  FUN_00224680(s);
  if ((*((s32 *) (g + 0xE30))) & 2)
  {
    u8 *g2 = D_0046FDFC;
    switch (s->state)
    {
      case 0:
        t = s->t2c + D_00470710;
        s->t2c = t;
        if (!(t < 8.0f))
      {
        s->state = 1;
      }
        break;

      case 1:
        break;

      case 2:
        t = s->t2c + D_00470710;
        s->t2c = t;
        if (!(t < 8.0f))
      {
        *((s32 *) (g2 + 0xE30)) &= ~2;
      }
        break;

    }

    s->t20 = s->t20 + D_00470710;
  }
  else
  {
    FUN_00224bb0(D_0058BB30);
    FUN_002249b0();
    if ((*D_0058BB38) == 0)
    {
      if ((*D_0058BB36) != 0)
      {
        s->t20 = s->t20 + D_00470710;
      }
      else
      {
        s->t20 = 0.0f;
      }
      return;
    }
  }
  t = s->t1c + D_00470710;
  s->t1c = t;
  if (!(t < 8.0f))
  {
    u8 *child;
    s->x4 = 1;
    s->t1c = 0.0f;
    s->selector = 0;
    *(TaskCallback *)(arg0 + 0x1C) = FUN_00222bf0 == 0 ? (TaskCallback)0 : FUN_00222bf0;
    child = s->child;
    *(TaskCallback *)(child + 0x1C) = FUN_0021f3a0 == 0 ? (TaskCallback)0 : FUN_0021f3a0;
  }
}
