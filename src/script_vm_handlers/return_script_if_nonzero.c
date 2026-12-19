#include "m2c_prelude.h"
typedef struct Script Script;
typedef struct Script_2C Script_2C;

/* 0x40 bytes; used by 7 functions; e.g. arg:0014CD10:arg1, arg:0014CDB0:arg1, arg:0014CE60:arg1 */
struct Script {
    u8 pad_0[0x20];
    s32 unk_20; /* 0x20 */
    u8 pad_24[0x4];
    s32 unk_28; /* 0x28 */
    Script_2C * unk_2C; /* 0x2c */
    u8 pad_30[0xc];
    s32 unk_3C; /* 0x3c */
};
typedef char dbz_size_check_Script[1 - 2 * (sizeof(Script) != 0x40)];

/* 0x8 bytes; used by 3 functions; e.g. arg:0014CD10:arg1>0x2c, arg:0014CDB0:arg1>0x2c, arg:0014CE60:arg1>0x2c */
struct Script_2C {
    s32 unk_0; /* 0x0 */
    s32 unk_4; /* 0x4 */
};
typedef char dbz_size_check_Script_2C[1 - 2 * (sizeof(Script_2C) != 0x8)];


s32 read_script_operand_word();

s32 return_script_if_nonzero(u8 **arg0, Script *arg1, s32 *arg2)
{
  if (read_script_operand_word(arg1, arg2) != 0)
  {
    if (((u32) arg1->unk_2C) >= ((u32) (arg1->unk_3C + (*((s32 *) (((s8 *) (*arg0)) + 0x40))))))
    {
      return 2;
    }
    *arg2 = ((volatile Script *) arg1)->unk_2C->unk_0;
    arg1->unk_2C = (Script_2C *) (&arg1->unk_2C->unk_4);
    goto block_5;
  }
  block_5:
  return 1;

}

