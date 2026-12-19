#include "m2c_prelude.h"

extern u8 *D_0051CB94[];
extern M2C_UNK D_0051CC20[];

void dispatch_record_word_18_unless_both_0x2800_flags_set(void)
{
  int new_var;
  u8 *var_s0;
  var_s0 = D_0051CB94[0];
  if (var_s0 != (&(*D_0051CC20)))
  {
    do
    {
      M2C_UNK (*func_ptr)(u8 *) = (M2C_UNK (*)(u8 *)) *((u32 *) (((s8 *) var_s0) + 0x18));
      if (func_ptr && ((*((s32 *) (((s8 *) var_s0) + 0x20))) & 0x2800) != 0x2800)
      {
        func_ptr(var_s0);
      }
      var_s0 = *((u8 **) (((s8 *) var_s0) + 0x24));
    }
    while (new_var = var_s0 != (&(*D_0051CC20)));
  }
}
