#include "m2c_prelude.h"

typedef struct { s32 idx; s32 pos; s32 s8; s32 sc; s32 s10; f32 s14; } O;

f32 distance_between_xyz_points(s32, s32);
extern f32 D_00470154;
extern u8 *D_00470570;
extern s32 D_005C2060[];
extern s32 D_005C206C[];
extern f32 D_005C2070[];
extern s32 *D_005C2074[];

s32 FUN_002cf180(O *o)
{
  f32 f;
  s32 *p = &D_005C206C[o->idx * 10];
  if (*p != 0)
    return 0;
  *p = *p + 1;
  D_005C2074[o->idx * 10] = &D_005C2060[o->idx * 10] + 6;
  o->s8 = 9;
  o->sc = 0;
  o->s10 = 0;
  f = D_00470154 / distance_between_xyz_points(*(s32 *)(D_00470570 + 0x264), o->pos);
  if (f > 1.0f)
    f = 1.0f;
  else
    f = f;
  o->s14 = f;
  D_005C2070[o->idx * 10] = f;
  return 1;
}
