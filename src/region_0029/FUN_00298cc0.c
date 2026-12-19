#include "m2c_prelude.h"

typedef struct Entry {
  s32 id;
  u32 a;
  s32 b;
  f32 c;
  f32 v[4];
  s32 x20;
  s32 pad24[2];
  s32 x2c;
  s32 x30;
  s32 x34;
  s32 x38;
  s32 pad3c;
} Entry;

typedef struct Mgr {
  u8 pad[0x80];
  Entry e[0x40];
} Mgr;

extern Mgr *D_005AA604[];

static inline Entry *find(Mgr *m, s32 id)
{
  s32 i;
  Entry *p = m->e;
  for (i = 0; i < 0x40; i++, p++) {
    if (p->id == id) return p;
  }
  return 0;
}
extern s32 FUN_002904c0(Entry *);

s32 FUN_00298cc0(s32 arg0, u32 arg1, s32 arg2, f32 *arg3, f32 fparg0)
{
  Entry *p;
  Mgr *m = D_005AA604[0];
  if (((!p) && (!p)) && (!p))
  {
  }
  p = find(m, arg0);
  if (p == 0)
  {
    p = find(m, -1);
  }
  p->id = arg0;
  p->a = arg1;
  p->b = arg2;
  p->c = fparg0;
  p->v[0] = arg3[0];
  p->v[1] = arg3[1];
  p->v[2] = arg3[2];
  p->v[3] = arg3[3];
  p->x20 = -1;
  p->x2c = -1;
  p->x30 = -1;
  p->x34 = -1;
  p->x38 = 100;
  return FUN_002904c0(p);
}

