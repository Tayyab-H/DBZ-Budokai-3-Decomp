#include "m2c_prelude.h"

s8 * resolve_script_operand_token(s32 a, s32 b);

s32 decrement_script_operand_low_byte(s32 arg0, s32 arg1, s32 arg2)
{
  s32 i;
  s8 *p;
  p = resolve_script_operand_token(arg1, arg2);
  for (i = 0; i < 4; i++)
  {
    *p -= 1;
    if (*p != 0xFF)
      break;
    p++;
  }
  return 1;
}
