#include "m2c_prelude.h"

extern s32 D_00470148;
extern s32 D_0047014C;
extern s32 D_00470150;
extern u8 *D_00470570;
extern s32 D_005C2060[];

void FUN_002cf820(void)
{
  s32 i;
  s32 *p;
  s32 v;

  i = 0;
  if (0 < *((s32 *) (((s8 *) D_00470570) + 0x88D8)))
  {
    p = D_005C2060;
    do
    {
      v = p[0];
      if (v != 0)
      {
        p[0] = v + 1;
        if (D_00470148 < v + 1)
        {
          p[0] = 0;
        }
      }
      v = p[1];
      if (v != 0)
      {
        p[1] = v + 1;
        if (D_0047014C < v + 1)
        {
          p[1] = 0;
        }
      }
      v = p[2];
      if (v != 0)
      {
        p[2] = v + 1;
        if (D_00470150 < v + 1)
        {
          p[2] = 0;
        }
      }
      p += 10;
      i++;
    }
    while (i < *((s32 *) (((s8 *) D_00470570) + 0x88D8)));
  }
}
