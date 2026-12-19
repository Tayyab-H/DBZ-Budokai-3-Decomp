#include "m2c_prelude.h"

M2C_UNK FUN_002cf820();
M2C_UNK dispatch_record_word_18_unless_both_0x2800_flags_set();
extern u8 *D_00470570;
extern f32 D_0051CD24[];

void background_main_callback(void)
{
  s32 var_v1;
  u8 *new_var;
  if ((*((s32 *) (((s8 *) D_00470570) + 0x88EC))) == 0)
  {
    var_v1 = (*((s8 *) (((s8 *) D_00470570) + 0x8AB2))) != 0;
    new_var = D_00470570;
    if (var_v1 != 0)
    {
      var_v1 = 1;
      if ((*((f32 *) (((s8 *) D_00470570) + 0x891C))) <= 0.0f)
      {
        var_v1 = 0;
      }
    }
    if ((var_v1 == 0) || ((*((s16 *) (((s8 *) D_00470570) + 0x8944))) != 0))
    {
      *D_0051CD24 = *((f32 *) (((s8 *) D_00470570) + 0x88F0));
      dispatch_record_word_18_unless_both_0x2800_flags_set(new_var);
      FUN_002cf820();
    }
  }
}

