#include "m2c_prelude.h"

void FUN_00290410(void *);
extern u8 *volatile D_005AA604[];
extern s32 D_005AA644[];

void FUN_00298910(int arg0)
{
  u8 *p = D_005AA604[0];
  s32 *var_s1;
  s32 i;
  if (arg0 != *(s8 *)(p + 0x11E0))
  {
    i = 0;
    D_005AA644[0] |= 1;
    *(s8 *)(p + 0x11E0) = arg0;
    p = D_005AA604[0];
    var_s1 = (s32 *)(p + 0x80);
    do
    {
      FUN_00290410(var_s1);
      i++;
      *var_s1 = -1;
      var_s1 += 0x10;
    }
    while (i < 0x40);
  }
}
