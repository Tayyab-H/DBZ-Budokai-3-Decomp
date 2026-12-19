#include "m2c_prelude.h"

extern s32 D_00470570;

s32 FUN_00216080(s32 arg0)
{
  u8 *new_var2;
  u8 *base;
  u8 *new_var;
  s8 *sub_ptr;
  s32 val;
  s32 sub;
  base = (u8 *) (D_00470570 + (arg0 * 0x2020));
  new_var2 = base + 0x830;
  val = *((s32 *) (base + 0x252C));
  if (((val == 0x22) || (val == 0x24)) || (val == 0x23))
  {
    return 0x1E;
  }
  if (val == 0x28)
  {
    return 0x1D;
  }
  if (val == 0x29)
  {
    return 0x1F;
  }
  new_var = new_var2;
  if (val == 0x25)
  {
    return 0x1C;
  }
  sub_ptr = (s8 *) new_var;
  sub = *((s32 *) (sub_ptr + 0xB9C));
  if (!((u32) (sub - 0x46) > 1U) || sub == 0x5B || sub == 0x5C)
  {
    return 0x20;
  }
  return 0x1B;
}
