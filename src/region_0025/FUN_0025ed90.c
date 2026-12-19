#include "m2c_prelude.h"

typedef struct { f32 x, y, z; s32 c; s32 idx; s32 id; } Obj;
void FUN_00248910(s32, s32);
void FUN_002529b0(s32, s32, f32 *);
typedef struct { u8 pad[0x8934]; s32 arr[1]; } Big;
extern Big *D_00470570;

s32 FUN_0025ed90(void *arg0, void *arg1)
{
  f32 v[4];
  Obj *o = *(Obj **)((u8 *)arg1 + 0x2C);
  s32 id = o->id;
  f32 z = o->z, y = o->y, x = o->x;
  s32 t = D_00470570->arr[o->idx];
  if (o->c == 1) {
    v[0] = z;
    v[1] = y;
    v[2] = x;
    v[3] = 1.0f;
    FUN_002529b0(id, t, v);
  } else {
    FUN_00248910(id, t);
  }
  return 1;
}
