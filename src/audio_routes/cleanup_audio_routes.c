#include "m2c_prelude.h"

s32 ADXT_GetStat();
M2C_UNK adxt_stop();
extern s8 D_00470204;
extern u8 *D_0047020C;

void cleanup_audio_routes(s32 arg0)
{
  s32 i;
  volatile s32 *p;
  if (arg0 != -1)
  {
    p = (s32 *) (D_0047020C + (arg0 * 0x10));
    p[1] = ADXT_GetStat(p[0]);
    if ((p[1] != 0) && (p[1] != 5))
    {
      adxt_stop(p[0]);
    }
    p[1] = 0;
    return;
  }
  for (i = 0, p = (s32 *) D_0047020C; i < D_00470204; i++, p += 4)
  {
    p[1] = ADXT_GetStat(p[0]);
    if ((p[1] != 0) && (p[1] != 5))
    {
      adxt_stop(p[0]);
    }
    p[1] = 0;
  }
}



