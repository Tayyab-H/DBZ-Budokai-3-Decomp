#include "m2c_prelude.h"

extern u8 *D_004708A4;

void FUN_00290a70(void *arg0)
{
  s32 var_a3;
  u8 *var_a2;
  u8 *var_a0;
  var_a0 = arg0;
  var_a3 = 0;
  var_a2 = D_004708A4 + 0x430;
  do
  {
    var_a3 += 8;
    *((s32 *) (((s8 *) var_a2) + 0xC)) = (s32) (*((s32 *) (((s8 *) var_a0) + 0)));
    *((s32 *) (((s8 *) var_a2) + 0x5C)) = (s32) (*((s32 *) (((s8 *) var_a0) + 4)));
    *((s32 *) (((s8 *) var_a2) + 0xAC)) = (s32) (*((s32 *) (((s8 *) var_a0) + 8)));
    *((s32 *) (((s8 *) var_a2) + 0xFC)) = (s32) (*((s32 *) (((s8 *) var_a0) + 0xC)));
    *((s32 *) (((s8 *) var_a2) + 0x14C)) = (s32) (*((s32 *) (((s8 *) var_a0) + 0x10)));
    *((s32 *) (((s8 *) var_a2) + 0x19C)) = (s32) (*((s32 *) (((s8 *) var_a0) + 0x14)));
    *((s32 *) (((s8 *) var_a2) + 0x1EC)) = (s32) (*((s32 *) (((s8 *) var_a0) + 0x18)));
    *((s32 *) (((s8 *) var_a2) + 0x23C)) = (s32) (*((s32 *) (((s8 *) var_a0) + 0x1C)));
    var_a0 += 0x20;
    var_a2 += 0x280;
  }
  while (var_a3 < 0x48);
}


