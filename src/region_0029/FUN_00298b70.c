#include "m2c_prelude.h"

void FUN_00290390(s32 arg0, s32 arg1);
extern s32 *D_005AA604[];

static inline s32 *find(s32 *base, s32 key)
{
    s32 *p = (s32 *)((u8 *)base + 0x80);
    s32 i = 0;
    do {
        if (*p == key) return p;
        i++;
        p = (s32 *)((u8 *)p + 0x40);
    } while (i < 0x40);
    return 0;
}

void FUN_00298b70(s32 arg0, s32 arg1)
{
  s32 *base;
  s32 *p;
  if (find(base = D_005AA604[0], arg1) == 0)
  {
    p = find(base, arg0);
    if (p != 0)
    {
      FUN_00290390(arg0, arg1);
      *p = arg1;
    }
  }
}

