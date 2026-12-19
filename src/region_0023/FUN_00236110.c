#include "m2c_prelude.h"

M2C_UNK memset_001258f8();
M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
extern u8 *D_00470570;
extern M2C_UNK D_0058BBB0[];

void FUN_00236110(void)
{
  s8 *var_s1;
  s32 temp_a0;
  s8 *new_var;
  s32 var_s0;
  var_s0 = 0;
  if (0 < (*((s32 *) (((s8 *) D_00470570) + 0x88D8))))
  {
    var_s1 = &(*D_0058BBB0);
    do
    {
      new_var = (s8 *) var_s1;
      if ((*((s32 *) (new_var + 4))) != 0)
      {
        release_file_work_reference(*((s32 *) (new_var + 0)));
        *((s32 *) (new_var + 0)) = 0;
        *((s32 *) (new_var + 4)) = 0;
      }
      else
      {
        temp_a0 = *((s32 *) (new_var + 0));
        if (temp_a0 != 0)
        {
          release_file_request(temp_a0, 0);
          *((s32 *) (new_var + 0)) = 0;
        }
      }
      var_s0 += 1;
      var_s1 += 0xC0;
    }
    while (var_s0 < (*((s32 *) (((s8 *) D_00470570) + 0x88D8))));
  }
  memset_001258f8(&(*D_0058BBB0), 0, 0x300);
}

