#include "m2c_prelude.h"

M2C_UNK copy_four_script_bytes_forward();
f32 read_script_operand_float(s32, s32);
u8 *resolve_script_operand_token_bank1(s32, s32);

s32 remainder_script_float_target_by_operand(s32 arg0, s32 arg1, s32 arg2)
{
  union { s32 i; f32 f; } sp3C;
  volatile f32 sp38;
  u8 *p;
  sp38 = read_script_operand_float(arg1, arg2);
  p = resolve_script_operand_token_bank1(arg1, arg2);
  sp3C.i = (p[3] << 24) | ((p[2] << 16) | (p[0] | (p[1] << 8)));
  if (0.0f != sp38)
  {
    sp38 = (f32) ((s32) sp3C.f % (s32) sp38);
  }
  copy_four_script_bytes_forward(p, (f32 *)&sp38);
  return 1;
}
