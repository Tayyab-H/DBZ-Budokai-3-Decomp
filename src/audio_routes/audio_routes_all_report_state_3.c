#include "m2c_prelude.h"

s32 ADXT_GetStat();
extern s8 D_00470204;
extern u8 *D_0047020C;

s32 audio_routes_all_report_state_3(s32 arg0)
{
  s32 temp_v0;
  s32 var_s1;
  u8 *var_s0;
  temp_v0 = -1;
  if (arg0 != temp_v0)
  {
    var_s0 = D_0047020C + (arg0 * 0x10);
    temp_v0 = ADXT_GetStat(*((s32 *) var_s0));
    *((s32 *) (var_s0 + 4)) = temp_v0;
    if (temp_v0 == 3)
      goto done;
    else
      return 0;
  }
  var_s1 = 0;
  var_s0 = D_0047020C;
  while (var_s1 < D_00470204)
  {
    temp_v0 = ADXT_GetStat(*((s32 *) var_s0));
    *((s32 *) (var_s0 + 4)) = temp_v0;
    if (temp_v0 != 3)
      return 0;
    var_s1++;
    var_s0 += 0x10;
  }
done:
  return 1;
}


