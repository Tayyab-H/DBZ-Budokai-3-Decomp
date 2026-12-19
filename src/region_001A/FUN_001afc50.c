#include "m2c_prelude.h"

M2C_UNK FUN_00131700();
typedef struct { u32 w[4]; } s128_t;
extern s128_t D_004312F0;
extern void *D_00470570;

void FUN_001afc50(void)
{
  struct { s128_t v; } sp;
  s8 *p = (s8 *) D_00470570;
  f32 f;
  if (*(s8 *)(p + 0x8975) == 1) return;
  f = *(f32 *)(p + 0x8920);
  if (f <= 0.0f) return;
  if (!(f <= 1.0f)) return;
  sp.v = D_004312F0;
  ((f32 *)&sp.v)[3] = *(f32 *)(p + 0x8920);
  FUN_00131700(&sp.v);
  f = *(f32 *)(p + 0x8920) - *(f32 *)(p + 0x8924) * *(f32 *)(p + 0x88F0);
  *(f32 *)(p + 0x8920) = f;
  *(f32 *)(p + 0x8920) = (f > 1.0f) ? 1.0f : ((f < 0.0f) ? 0.0f : f);
}
