#include "m2c_prelude.h"

void FUN_00284060(s32, s32);
void FUN_0029ac30(void);
s32 FUN_002a1020(s32);
void FUN_002a1510(f32 *);
f32 FUN_002b06a0(void);
extern u8 *D_004708D0;
extern s32 D_00511448[];
extern void FUN_002a17d0();

typedef struct { u8 pad[0x5C]; f32 a; f32 b; } S;

void FUN_002a18a0(u8 *arg0)
{
  struct 
  {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
  } v;
  S *s;
  void *fp;
  s = (S *) D_004708D0;
  v.x = 1.0f;
  v.y = 1.0f;
  v.z = 1.0f;
  v.w = 1.0f;
  *((f32 *) &v + 3) = s->a / s->b;
  s->a = s->a + FUN_002b06a0();
  FUN_002a1510(&v.x);
  if ((s->a <= s->b) && (FUN_002a1020(3) != 0))
  {
    return;
    v.z = 1.0f;
  }
  FUN_0029ac30();
  FUN_00284060(D_00511448[0], D_00511448[0]);
  s->a = 0.0f;
  s->b = 120.0f;
  fp = (void *) FUN_002a17d0;
  if (fp == 0)
  {
    fp = 0;
  }
  *((void **) (arg0 + 0x1C)) = fp;
}


