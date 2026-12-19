#include "m2c_prelude.h"

M2C_UNK FUN_002ecac0();
M2C_UNK initialize_game_mode_runtime();
extern s32 D_004705F8;
extern s32 D_004705FC;
extern s32 D_00470600;
extern s32 D_00470604;
extern s8 D_004B4B40[];
extern s8 D_004B4BB1[];
extern s8 D_004B4BB2[];
extern void follow_mode_0x08_request();

void finish_mode_0x08_request(u8 *arg0)
{
  M2C_UNK *var_v0;
  s32 temp_a0;
  s32 temp_a1;
  s32 var_v1;
  if ((*D_004B4BB1) != 0)
  {
    initialize_game_mode_runtime(*D_004B4BB2);
    var_v1 = 1;
  }
  else
  {
    var_v1 = 0;
  }
  if ((var_v1 == 0) && (D_004705F8 != 0))
  {
    temp_a1 = D_00470600;
    temp_a0 = D_00470604;
    D_004705F8 = 0;
    D_004705FC = 0;
    *D_004B4B40 = (s8) temp_a1;
    D_00470604 = -1;
    D_00470600 = temp_a0;
    switch (*D_004B4B40) {
      case 8:
      var_v0 = (&follow_mode_0x08_request == (void *)0) ? (void *)0 : &follow_mode_0x08_request;
      M2C_FIELD(arg0, M2C_UNK **, 0x1C) = var_v0;
        break;
    }
    FUN_002ecac0(temp_a0, temp_a1);
  }
}

