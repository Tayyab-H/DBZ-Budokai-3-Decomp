#include "m2c_prelude.h"

s32 FUN_002ca4f0(void);
s32 FUN_002ca690(void);
s32 FUN_002ca730(void);
extern s32 D_004565B0[];
extern u8 *D_0047091C;

s32 FUN_002cc120(u8 *arg0)
{
  s32 temp_v1;
  s32 var_a1;
  s32 var_v0;
  var_v0 = -3;
  if (D_0047091C != 0 && (temp_v1 = *(s32 *)(D_0047091C + 0xC), temp_v1 >= 0) && temp_v1 < 0x22)
    var_a1 = D_004565B0[temp_v1];
  else
    var_a1 = 0;
  if (var_a1 & 2) var_v0 = -2;
  if (var_a1 & 4) var_v0 = -2;
  switch (*(s32 *)(D_0047091C + 0xC))
  {
    case 17:
      var_v0 = FUN_002ca730();
      break;
    case 19:
      {
        u8 *p = D_0047091C;
        var_v0 = -2;
        switch (*(s32 *)(p + 0x20))
        {
        case 2:
        if (*(s32 *)(*(u8 **)p + 0x1350) == *(s8 *)(arg0 + 6))
          var_v0 = 0;
        break;
        }
      }
      return var_v0;
    case 21:
      var_v0 = FUN_002ca690();
      break;
    case 33:
      var_v0 = FUN_002ca4f0();
      break;
  }
  return var_v0;
}
