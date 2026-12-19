#include "m2c_prelude.h"

M2C_UNK copy_four_script_bytes_forward();
f32 read_script_operand_float();
void * resolve_script_operand_token_bank1();

s32 divide_script_float_target_by_operand(void *arg0, s32 arg1, s32 arg2)
{
  volatile union { u32 word; f32 value; } sp3C;
  volatile f32 sp38;
  f32 temp_f0;
  void *temp_v0;
  temp_f0 = read_script_operand_float(arg1, arg2);
  sp38 = temp_f0;
  temp_v0 = resolve_script_operand_token_bank1(arg1, arg2);
  sp3C.word = ((*((u8 *) (((s8 *) temp_v0) + 3))) << 0x18) | (((*((u8 *) (((s8 *) temp_v0) + 2))) << 0x10) | ((*((u8 *) (((s8 *) temp_v0) + 0))) | ((*((u8 *) (((s8 *) temp_v0) + 1))) << 8)));
  if (sp38 != 0.0f) {
    sp38 = sp3C.value / sp38;
  }
  copy_four_script_bytes_forward(temp_v0, &sp38);
  return 1;
}



