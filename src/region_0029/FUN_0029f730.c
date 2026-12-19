#include "m2c_prelude.h"

typedef struct { f32 a; f32 b; f32 c; f32 t; s32 state; } S;

void FUN_0029f730(S *p, f32 dt);

void FUN_0029f730(S *p, f32 dt)
{
  f32 t;
  switch (p->state) {
  case 0:
    t = p->t + dt;
    p->t = t;
    if (!(t < p->a)) {
      p->state++;
      FUN_0029f730(p, dt);
    }
    break;
  case 1:
    p->t = p->t + dt;
    t = p->c;
    if (!(t < 0.0f) && !(p->t - p->a < t)) {
      p->state++;
    }
    break;
  case 2:
    t = p->t + dt;
    p->t = t;
    if (!(t - p->a - p->c < p->b)) {
      p->state++;
    }
    break;
  }
}
