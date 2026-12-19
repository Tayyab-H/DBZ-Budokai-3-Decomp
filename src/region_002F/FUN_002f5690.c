#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;
typedef void (*FrameCallback)(tcb_record *);

u8 * allocate_pool_block();
M2C_UNK memcpy_00125740();
M2C_UNK memset_001258f8();
tcb_record *register_tcb(FrameCallback, FrameCallback, u32, u32, u32, const char *);
extern M2C_UNK D_0046F7B0[];
extern const char D_0046F798[];
extern u8 *D_00470970;
extern void FUN_002f5260(tcb_record *);

void FUN_002f5690(s32 arg0, unsigned short arg1)
{
  s32 var_a1;
  u8 *temp_s1;
  s8 *new_var;
  tcb_record *temp_v0;
  u8 *temp_v0_2;
  u8 *var_a0;
  temp_s1 = D_00470970;
  temp_v0 = *((tcb_record **) (temp_s1 + 0x10)) = register_tcb(&FUN_002f5260, 0, arg1 & 0xFFFF, 8, 2, D_0046F798);
  *((u8 **) (((s8 *) temp_v0) + 0x30)) = (temp_v0_2 = allocate_pool_block(0x10C, 0, &(*D_0046F7B0), 0x84));
  memset_001258f8(temp_v0_2, 0, 0x10C);
  var_a1 = 0;
  var_a0 = temp_v0_2;
  do
  {
    *((u16 *) (((s8 *) var_a0) + 0xC2)) = 0xFFFF;
    *((u16 *) (((s8 *) var_a0) + 0xC4)) = 0xFFFF;
    var_a1 += 6;
    *((u16 *) (((s8 *) var_a0) + 0xC6)) = 0xFFFF;
    *((u16 *) (((s8 *) var_a0) + 0xC8)) = 0xFFFF;
    *((u16 *) (((s8 *) var_a0) + 0xCA)) = 0xFFFF;
    *((u16 *) (((s8 *) var_a0) + 0xCC)) = 0xFFFF;
    var_a0 += 0xC;
  }
  while (var_a1 < 0x24);
  memcpy_00125740(temp_v0_2 + 0x94, arg0, 0x28);
}
