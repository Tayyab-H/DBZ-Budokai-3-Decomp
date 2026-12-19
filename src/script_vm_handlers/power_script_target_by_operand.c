#include "m2c_prelude.h"

f32 MEM_CopySq8_0011f6b0(f32 a, f32 b);
M2C_UNK copy_four_script_bytes_forward();
s32 read_script_operand_word();
void * resolve_script_operand_token();

s32 power_script_target_by_operand(void *arg0, s32 arg1, s32 arg2)
{
  u8 *p;
  s32 v;
  s32 sp3C;
  sp3C = read_script_operand_word(arg1, arg2);
  p = resolve_script_operand_token(arg1, arg2);
  v = (p[3] << 24) | ((p[2] << 16) | (p[0] | (p[1] << 8)));
  sp3C = (s32) MEM_CopySq8_0011f6b0((f32) v, (f32) sp3C);
  copy_four_script_bytes_forward(p, &sp3C);
  return 1;
}
