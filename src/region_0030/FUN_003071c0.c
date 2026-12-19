#include "m2c_prelude.h"

M2C_UNK FUN_00260c40();
M2C_UNK FUN_002b6140();
M2C_UNK FUN_00306140();
M2C_UNK FUN_00306210();
s32 queue_file_read_by_id();
extern s128 D_00458E70[];
extern u8 *D_0047097C;

void FUN_003071c0(void)
{
  s128 sp40[11];
  u8 *s0;
  s128 *src;
  s128 *dst;
  s32 n;
  s32 *p;
  s32 cnt;
  s32 ret;
  FUN_00306210();
  FUN_00306140();
  FUN_002b6140();
  FUN_00260c40();
  p = D_00458E70;
  s0 = D_0047097C;
  src = p;
  dst = sp40;
  n = 0xB;
  do
  {
    n -= 1;
    *dst = *src;
    src++;
    dst++;
  }
  while (n > 0);
  cnt = 0;
  p = (s32 *) sp40;
  do
  {
    ret = queue_file_read_by_id(*p, 0, 1);
    p++;
    cnt += 1;
    *((s32 *) (s0 + 0x24)) = ret;
    s0 += 4;
  }
  while (cnt < 0x2C);
}





