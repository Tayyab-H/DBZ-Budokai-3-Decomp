#include "m2c_prelude.h"

s32 sceSifCallRpc();
s32 sceSifCheckStatRpc();
extern u8 *D_00470320;
extern M2C_UNK D_0047E3C0[];

s32 FUN_00144430(u8 *arg0)
{
  s8 *new_var;

  do
  {
  }
  while (sceSifCheckStatRpc(&(*D_0047E3C0)) != 0);
  new_var = (s8 *) D_00470320;
  *((s32 *) (new_var + 0)) = (s32) (*((s32 *) (((s8 *) arg0) + 0)));
  *((s32 *) (new_var + 4)) = (s32) (*((s32 *) (((s8 *) arg0) + 4)));
  *((s32 *) (new_var + 8)) = (s32) (*((s32 *) (((s8 *) arg0) + 8)));
  *((s32 *) (new_var + 0xC)) = (s32) (*((s32 *) (((s8 *) arg0) + 0xC)));
  *((s32 *) (new_var + 0x10)) = 0;
  return -(sceSifCallRpc(&(*D_0047E3C0), 0xF, 3, D_00470320, 0x20, 0, 0, 0, 0) < 0);
}
