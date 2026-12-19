#include "m2c_prelude.h"

u8 *claim_pool_block(u8 *, s32, s32);
u8 *find_pool_block(s32, s32);
M2C_UNK memset_001258f8();
M2C_UNK strncpy_00128040();
extern s32 D_004702C0;
extern s32 D_004702C4;
extern volatile s32 D_004702C8;
extern s32 D_004702D4;
extern M2C_UNK (* volatile D_004702DC)();

u8 *allocate_pool_block(s32 arg0, u32 arg1, const char *arg2, s32 arg3)
{
  s32 var_s1;
  u8 *volatile *boundary;
  u8 *temp_s0;
  u8 *temp_v1;
  arg0 = (arg0 + 0x3F) & (~0x3F);
  var_s1 = 0;
  switch (arg1)
  {
    {
      case 2:
        break;

    }
    case 3:
      var_s1 = 1;
      break;

    case 1:
      var_s1 = 1;

    default:
      if (D_004702D4 != 0)
    {
      var_s1 = 1 - var_s1;
    }
      break;

  }

  temp_s0 = find_pool_block(arg0, var_s1);
  if (temp_s0 == 0)
  {
    if (D_004702DC != 0)
    {
      D_004702DC();
    }
    return 0;
  }
  temp_s0 = claim_pool_block(temp_s0, arg0, var_s1);
  D_004702C0 += 1;
  if (arg1 == 0)
  {
    D_004702C4 += 1;
  }
  D_004702C8 -= *((s32 *) (temp_s0 + 0));
  D_004702C8 += 0x40;
  boundary = (u8 *volatile *)(temp_s0 + 0x18);
  *((s32 *) (*boundary + 4)) = arg3;
  *((s32 *) (temp_s0 + 0x1C)) = (s64) 0xD2ACD2ACLL;
  *((s32 *) (*boundary)) = (s32) 0xD2ACD2ACu;
  memset_001258f8(temp_s0 + 4, 0, 0x10);
  strncpy_00128040(temp_s0 + 4, arg2, 0xF);
  if (arg1 == 1)
  {
    temp_v1 = *(u8 **)(temp_s0 + 0x18);
    *((s32 *) (temp_v1 + 0x10)) |= 1;
  }
  return temp_s0 + 0x20;
}


