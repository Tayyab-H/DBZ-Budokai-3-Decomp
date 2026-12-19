#include "m2c_prelude.h"

void FUN_00280d90(void *a, f32 x, f32 y);
void FUN_002b7200(void *a, f32 x, f32 y);
void FUN_002f9510(void *a);

typedef struct {
  char pad[0x28];
  void *p28;
  void *p2C;
  void *p30;
  char pad2[0x5C - 0x34];
  f32 f5C;
  f32 f60;
  f32 f64;
} S;

void FUN_0027da00(void *arg0, f32 a, f32 b)
{
  S *s = *(S **)((s8 *)arg0 + 0x30);
  f32 t;
  s->f60 = a;
  t = (a - s->f5C) / b;
  s->f64 = t;
  s->f5C = s->f5C + t;
  if (s->p28 != 0) FUN_002f9510(s->p28);
  if (s->p2C != 0) FUN_00280d90(s->p2C, a, b);
  if (s->p30 != 0) FUN_002b7200(s->p30, a, b);
}
