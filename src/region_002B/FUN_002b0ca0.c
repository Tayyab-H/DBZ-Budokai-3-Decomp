#include "m2c_prelude.h"

typedef struct {
  u8 pad[0x10];
  u16 a;
  u16 b;
  u8 pad2[0x14];
} Entry2B0CA0;

s32 func_2B0CA0(u8 *arg0, s32 arg1);
extern u8 *D_00470900;
extern Entry2B0CA0 D_004E0660[];

static inline s32 is_free_2B0CA0(u8 *arg0, s32 id)
{
  s32 i;
  s32 *p;
  s32 v;

  i = 0;
  p = (s32 *) arg0;
  for (; i < 7; i++)
  {
    v = p[11];
    if (v <= 0)
      break;
    if (v == id)
      return 0;
    p++;
  }
  return 1;
}

s32 FUN_002b0ca0(u8 *arg0, s32 arg1)
{
  s32 *slot;
  s32 *base;
  s32 id;
  s32 i;
  s32 *p;
  s32 *new_var;
  s32 v;
  int new_var2;
  Entry2B0CA0 *e;
  new_var2 = 1;
  base = ((s32 *) arg0) + 0x2E;
  new_var = &((s32 (*)[1]) base)[new_var2][arg1];
  slot = new_var;
  id = *slot;
  if (!is_free_2B0CA0(arg0, id))
  {
    *((s32 *) (D_00470900 + 0x30)) = 4;
    return 0;
  }
  for (i = 0, p = base; i < 7; i++, p++)
  {
    if (i != arg1)
    {
      v = p[new_var2];
      if (v > 0)
      {
        e = &D_004E0660[v];
        if (((e->a == id) || (e->b == id)) && (func_2B0CA0(arg0, i) == 0))
        {
          return 0;
        }
      }
    }
  }

  *slot = -1;
  *base = (*base) - new_var2;
  return new_var2;
}



