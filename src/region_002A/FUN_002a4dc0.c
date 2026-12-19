#include "m2c_prelude.h"

typedef struct { u8 pad[0x10]; void *p; } S;
typedef struct { u16 f; u8 pad[0xB6]; } E;
extern u8 D_002A4D60[];
extern E D_00492FCE[];
extern s8 D_004B4B63[];

s32 FUN_002a4dc0(S *arg0)
{
  arg0->p = D_002A4D60;
  if (D_00492FCE[D_004B4B63[0]].f & 8)
  {
    arg0->p = 0;
    return 1;
  }
  return 3;
}
