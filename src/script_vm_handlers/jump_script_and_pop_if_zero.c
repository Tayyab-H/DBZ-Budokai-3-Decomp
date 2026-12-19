#include "m2c_prelude.h"

s32 read_script_operand_word();

s32 jump_script_and_pop_if_zero(void **arg0, void *arg1, s32 *arg2)
{
  s8 *new_var;
  s32 temp_s2;
  s32 temp_v0;
  temp_s2 = read_script_operand_word(arg1, arg2);
  temp_v0 = read_script_operand_word(arg1, arg2);
  if (temp_s2 == 0)
  {
    if (((u32) (*((u32 *) (((s8 *) arg1) + 0x2C)))) >= ((u32) ((*((s32 *) (((s8 *) arg1) + 0x3C))) + (*((s32 *) (((s8 *) (*arg0)) + 0x40))))))
    {
      return 2;
    }
    new_var = (s8 *) arg1;
    *arg2 = temp_v0;
    *((u32 *) (new_var + 0x2C)) = (u32) ((*((u32 *) (new_var + 0x2C))) + 4);
    goto block_5;
    *arg2 = temp_v0;
  }
  block_5:
  return 1;

}


