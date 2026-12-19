#include "m2c_prelude.h"

M2C_UNK adxt_set_out_vol();
M2C_UNK adxt_stop();
extern s32 D_00470200;
extern s8 D_00470204;
extern u8 *D_0047020C;
extern s32 D_00470214;
extern s32 D_00470218;
extern s32 D_0047021C;

void reset_audio_routes(void)
{
  s32 var_s1;
  u8 *var_s0;
  D_00470200 = 0x3F800000;
  D_0047021C = (s32) D_00470204;
  var_s1 = 0;
  var_s0 = D_0047020C;
  while (var_s1 < D_00470204)
  {
    adxt_stop(*((s32 *) (((s8 *) var_s0) + 0)));
    *((s32 *) (((s8 *) var_s0) + 4)) = 0;
    *((s32 *) (((s8 *) var_s0) + 8)) = 0x3F800000;
    *((s32 *) (((s8 *) var_s0) + 0xC)) = 0;
    adxt_set_out_vol(*((s32 *) (((s8 *) var_s0) + 0)), 0);
    *((s8 *) (D_00470214 + var_s1)) = var_s1;
    *((s8 *) (D_00470218 + var_s1)) = 1;
    var_s1 += 1;
    var_s0 += 0x10;
  }

}


