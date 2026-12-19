#include "m2c_prelude.h"

s32 create_script_vm_thread(u8 *, s32, s32);
s32 read_script_operand_word();

s32 spawn_script_child_from_stack_priority(u8 **arg0, u8 *arg1, s32 arg2)
{
  M2C_UNK (*temp_v1)(s32, u8 *);
  s32 temp_v0;
  s32 off = read_script_operand_word(arg1, arg2);
  s32 p = *((s32 *) (((s8 *) (*((u8 **) (((s8 *) arg1) + 0x2C)))) + 4));
  temp_v0 = create_script_vm_thread(*arg0, (*((s32 *) (((s8 *) arg1) + 0x20))) + off, p);
  temp_v1 = *((M2C_UNK (**)(s32, u8 *)) (((s8 *) (*arg0)) + 0x50));
  if (temp_v1 != ((void *) 0))
  {
    p = temp_v0;
    p = p + 0x30;
    temp_v1(p, arg1);
  }
  return 1;
}

