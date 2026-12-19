#include "m2c_prelude.h"

extern void *D_004708CC;

void FUN_002a0a60(s32 arg0, s32 arg1)
{
  void *new_var2;
  s32 var_a1;
  s32 var_t0;
  s32 *new_var;
  unsigned int new_var3;
  void *temp_v1;
  s32 *tbl54 = *((s32 **) (((u8 *) D_004708CC) + 0x54));
  u8 *new_var4;
  new_var2 = D_004708CC;
  tbl54[arg0] = arg1;
  new_var4 = (u8 *) new_var2;
  var_t0 = 0;
  if (0 < (*((s32 *) new_var2)))
  {
    var_a1 = 0;
    new_var = (s32 *) new_var2;
    do
    {
      var_t0 += 1;
      temp_v1 = ((u8 *) (*((s32 **) ((*((u8 **) (new_var4 + 0x48))) + var_a1)))) + (arg0 << 5);
      *((s32 *) (((u8 *) temp_v1) + 0x18)) = 0;
      *((s32 *) (((u8 *) temp_v1) + 0x1C)) = 0;
      var_a1 += 4;
    }
    while (var_t0 < (*new_var));
    var_a1 = 0;
  }
}






