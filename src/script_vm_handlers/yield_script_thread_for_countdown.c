#include "m2c_prelude.h"

s32 read_script_operand_word();

s32 yield_script_thread_for_countdown(s32 arg0, s32 arg1, s32 arg2)
{
  s32 var_v0;
  var_v0 = read_script_operand_word(arg1, arg2) - 1;
  if (var_v0 < 0)
  {
    var_v0 = 0;
  }
  return (var_v0 << 8) + 3;
}

