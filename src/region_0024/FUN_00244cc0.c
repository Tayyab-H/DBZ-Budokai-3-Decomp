#include "m2c_prelude.h"

M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK release_pool_block();
extern s32 D_0046FE4C;

void FUN_00244cc0(u32 arg0, s32 arg1)
{
  s32 *s1;
  s32 *q;
  s32 i;
  s1 = (s32 *) (((u8 *) ((D_0046FE4C + ((i = arg0) * 0x480)) + (arg1 * 0x220))) + 0x50);
  if (s1[1] != 0)
  {
    release_file_work_reference(s1[0]);
    s1[0] = 0;
    s1[1] = 0;
  }
  else
  {
    if (s1[0] != 0)
    {
      release_file_request(s1[0], 0, i * 0x480);
      s1[0] = 0;
    }
  }
  i = 0;
  q = s1;
  do
  {
    if (q[72] != 0)
    {
      release_pool_block(q[72]);
    }
    i += 1;
    q[72] = 0;
    q += 1;
  }
  while (i < 0x40);
}


