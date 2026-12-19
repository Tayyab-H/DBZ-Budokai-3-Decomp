#include "m2c_prelude.h"

s32 read_script_operand_word();

s32 return_script_subroutine_or_restart(void **arg0, void *arg1, s32 *arg2)
{
  s32 temp_v0;
  temp_v0 = read_script_operand_word(arg1, arg2);
  if (((u32) (*((u32 *) (((s8 *) arg1) + (0x2C & 0xFFFFFFFFFFFFFFFF))))) >= ((u32) ((*((s32 *) (((s8 *) arg1) + 0x3C))) + (*((s32 *) (((s8 *) (*arg0)) + 0x40))))))
  {
    return 2;
    *arg2 = temp_v0;
  }
  *arg2 = temp_v0;
  *((u32 *) (((s8 *) arg1) + 0x2C)) = (u32) ((*((u32 *) (((s8 *) arg1) + 0x2C))) + 4);
  return 1;
}


