#include "m2c_prelude.h"

M2C_UNK FUN_00208f70();
M2C_UNK FUN_00209390();
M2C_UNK FUN_00249d50();
M2C_UNK set_character_render_scalar_disabled();
typedef struct { s32 a, b, c, d; } E;
extern E *D_0046FE54;
extern s8 D_004703F4;
extern u8 *D_00470570;

typedef struct {
  f32 t; s16 fl; s16 p6; u8 *o; u8 pad[0x44 - 0xC]; u8 *e54; u8 *e58; s32 pad2; f32 v5c;
} S;

s32 FUN_0024b810(S *arg0)
{
  f32 f;
  s32 fl;
  s32 idx;
  u8 *o = arg0->o;
  fl = arg0->fl;
  idx = *(s32 *)(o + 0x1350);
  if (fl & 0x8000) return 1;
  if (!(fl & 0x4000) && (arg0->t <= 12.0f || (fl & 0x2000)))
  {
    set_character_render_scalar_disabled(o);
    if (arg0->e54) FUN_00209390(arg0->e54);
    if (arg0->e58) FUN_00209390(arg0->e58);
    arg0->t = 12.0f;
    arg0->fl |= 0x4000;
  }
  f = D_00470570 ? *(f32 *)(D_00470570 + 0x88F0) : (D_004703F4 != 3 ? 1.0f : 1.2f);
  arg0->t = arg0->t - f;
  if (arg0->t < 0.0f) { arg0->t = 0.0f; arg0->fl |= 0x8000; }
  if (D_00470570) f = *(f32 *)(D_00470570 + 0x88F0);
  else f = D_004703F4 != 3 ? 1.0f : 1.2f;
  arg0->v5c += f;
  if (D_0046FE54[idx + 3].c == 0 && !(arg0->v5c <= 5.0f)) FUN_00249d50(arg0, 1);
  else if (D_0046FE54[idx + 3].d == 0 && !(arg0->v5c <= 10.0f)) FUN_00249d50(arg0, 2);
  else if (D_0046FE54[idx + 4].a == 0 && !(arg0->v5c <= 15.0f)) FUN_00249d50(arg0, 3);
  if (arg0->e54) { FUN_00208f70(arg0->e54); if (*(s32 *)(arg0->e54 + 0x38) < 0) arg0->e54 = 0; }
  if (arg0->e58) { FUN_00208f70(arg0->e58); if (*(s32 *)(arg0->e58 + 0x38) < 0) arg0->e58 = 0; }
  return 0;
}
