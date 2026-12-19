#include "m2c_prelude.h"

s8 FUN_0027d3b0(s16, s16);
void FUN_00282c10(s32);
M2C_UNK FUN_002b6140();
M2C_UNK FUN_002e3500();
M2C_UNK FUN_002e8f90();
void FUN_002f91c0(void *, s64);
M2C_UNK FUN_003103b0();
u8 * allocate_pool_block();
M2C_UNK memcpy_00125740();
M2C_UNK memset_001258f8();
typedef struct tcb_record tcb_record;
tcb_record *register_tcb(void (*)(tcb_record *), void (*)(tcb_record *), u32, u32, u32, const char *);
extern const char D_0046B6C0[];
extern M2C_UNK D_0046B6D0[];
extern const s16 D_0046B5B0[];
extern s8 D_00470814;
extern s8 D_004B4B41[];
extern s8 D_004B4B59[];
extern s16 D_0058F664[];
extern s8 D_0058F668[];
extern u8 D_0058F66E[];
extern u8 D_0058F670[];
extern u8 D_005C4140[];
extern void FUN_0027d1d0(tcb_record *);

u8 *FUN_0027e2d0(u8 arg0, u8 arg1, u8 arg2, s8 arg3, u8 choice, u8 subchoice, u8 flags, u8 finish_mode)
{
  u8 spAE;
  u8 spAF;
  s8 *new_var8;
  s8 *new_var4;
  int new_var2;
  s16 temp_v0_2;
  s32 temp_a3_2;
  unsigned long long new_var10;
  s8 row_index;
  u8 temp_s0;
  u64 var_s1;
  s8 *new_var5;
  s32 temp_a0;
  s8 *new_var;
  u8 temp_a1;
  s16 temp_a3;
  u64 choice_mask;
  s32 var_a2_2;
  s32 var_a1;
  volatile long long new_var7;
  s32 var_a3;
  const s16 *var_a2;
  s32 var_v0_2;
  s8 temp_a0_2;
  s8 temp_a0_3;
  s64 *new_var6;
  s8 temp_a0_4;
  s8 temp_a2;
  s8 temp_v0_3;
  u32 var_v0_3;
  u8 temp_v0_4;
  u8 *temp_s5;
  u8 *temp_v0;
  u8 *var_v0;
  spAF = flags;
  spAE = finish_mode;
  row_index = arg3;
  var_s1 = 0;
  temp_s5 = (u8 *) register_tcb(&FUN_0027d1d0, 0, 0x2800, 8, 2, D_0046B6C0);
  temp_v0 = (*((u8 **) (((s8 *) temp_s5) + 0x30)) = allocate_pool_block(0x80, 0, &(*D_0046B6D0), 0x156));
  memset_001258f8(temp_v0, 0, 0x80);
  temp_a0 = row_index;
  *((u8 *) (temp_v0 + 7)) = (arg1 & 1) != 0;
  if (temp_a0 == (-1))
  {
    *((u8 **) (temp_v0 + 0x78)) = (u8 *) D_005C4140 + *((u8 *) (temp_v0 + 7)) * 0xB80 + 0x10;
  }
  else
  {
    *((u8 **) (temp_v0 + 0x78)) = (u8 *) D_005C4140 + temp_a0 * 0xB80 + 0x10;
  }
  temp_s0 = arg0;
  temp_s0 = temp_s0 & 0xFF;
  new_var4 = (s8 *) temp_v0;
  if (temp_s0 == 6)
  {
    FUN_002e8f90(*((u8 **) (new_var4 + 0x78)), *D_004B4B41, *D_004B4B59, D_00470814);
  }
  else
  {
    FUN_002e8f90(*((u8 **) (new_var4 + 0x78)), *D_004B4B41, *D_004B4B59, (u8) (*((u8 *) (new_var4 + 7))));
  }
  new_var2 = 0x20;
  var_a2 = D_0046B5B0;
  var_a3 = 0;
  do
  {
    if (*((u64 *) (*((u8 **) (new_var4 + 0x78)) + 0x38)) & (1ULL << var_a3))
    {
      temp_v0_2 = *var_a2;
      if (temp_v0_2 != (-1))
      {
        var_s1 |= 1ULL << temp_v0_2;
      }
    }
    var_a3 += 1;
    var_a2 += 1;
  }
  while (var_a3 < 0x2C);
  *((u64 *) (new_var4 + 0x20)) = ((u64)0xFFFFFF << 32) | 0xFFFFFFFFu;
  new_var10 = 3;
  if (temp_s0 == 1)
  {
    *((u64 *) (new_var4 + 0x20)) &= (4ULL << 32) | 0x23C9Du;
  }
  switch (temp_s0)
  {
    case 2:
    case 3:
    case 4:
      var_s1 |= 0x40ULL << 32;
      break;
  }
  var_a2_2 = 0;
  var_a1 = 0;
  *((u64 *) (new_var4 + 0x10)) = var_s1 & *((u64 *) (new_var4 + 0x20));
  *((u64 *) (new_var4 + 0x18)) = var_s1 & *((u64 *) (new_var4 + 0x20));
  do
  {
    if (*((u64 *) (new_var4 + 0x10)) & (1ULL << var_a1))
    {
      var_a2_2 += 1;
    }
    var_a1 += 1;
  }
  while (var_a1 < 0x27);
  *((s8 *) (new_var4 + 9)) = var_a2_2;
  FUN_002f91c0(*((void **) (new_var4 + 0x28)), *((s64 *) (new_var4 + 0x10)));
  *((u8 *) temp_v0) = 1;
  temp_a1 = choice;
  /* Retail menu state keeps the choice in 0..38, including sentinel 38. */
  choice_mask = 1ULL << temp_a1;
  *((s8 *) (temp_v0 + 2)) = -1;
  *((s8 *) (temp_v0 + 1)) = 0;
  *((u8 *) (temp_v0 + 3)) = (temp_a1 == 0x26);
  new_var8 = (s8 *) temp_v0;
  *((u8 *) (temp_v0 + 4)) = (u8) ((*((u64 *) (new_var8 + 0x10)) & choice_mask) ? (u32) temp_a1 : 0u);
  if (temp_a1 == 0x26)
  {
    var_v0_3 = 0;
  }
  else
  {
    var_v0_3 = (u32) subchoice & 0xFFu;
  }
  *((u8 *) (new_var8 + 5)) = (u8) var_v0_3;
  *((u8 *) (new_var8 + 0xC)) = spAF;
  *((u8 *) (new_var8 + 0xD)) = spAE;
  *((s8 *) (new_var8 + 6)) = arg1;
  *((u8 *) (new_var8 + 0xA)) = arg0;
  *((s8 *) (new_var8 + 8)) = arg2;
  *((s32 *) (new_var8 + 0x2C)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0x30)) = 0;
  *((s32 *) (new_var8 + 0x5C)) = 0x3F800000;
  *((s32 *) (((s8 *) temp_v0) + 0x60)) = 0x3F800000;
  *((s32 *) (new_var8 + 0x64)) = 0;
  new_var = new_var8;
  temp_a3 = (s16) *((u8 *) (new_var + 7));
  *((&(*D_0058F664)) + temp_a3) = (s16) (*((s8 *) (new_var8 + 4)));
  temp_a2 = *((s8 *) (new_var + 5));
  *((&(*D_0058F668)) + temp_a3) = temp_a2;
  *((&(*D_0058F66E)) + temp_a3) = *((u8 *) (new_var + 0xC));
  *((&(*D_0058F670)) + temp_a3) = *((u8 *) (new_var8 + 0xD));
  temp_v0_3 = FUN_0027d3b0(*((u8 *) (temp_v0 + 7)), 0);
  *((s8 *) (new_var8 + 5)) = temp_v0_3;
  new_var4 = *((u8 **) (new_var + 0x78));
  (*((s8 *) (new_var + 4)))[new_var4 + 0x420] = temp_v0_3;
  temp_v0_4 = *((u8 *) (new_var + 0xA));
  switch (temp_v0_4)
  {
    case 2:

    case 3:

    case 4:
      FUN_00282c10((u16) ((*((u8 *) (new_var + 7)) == 0) ? 1 : 2));
      break;

    case 5:
      temp_a0_2 = *((s8 *) (new_var + 4));
      if (temp_a0_2 != 0x26)
    {
      memcpy_00125740(temp_v0 + 0x6C, ((*((u8 **) (new_var + 0x78))) + (temp_a0_2 * 0xC)) + 0x258, 0xC);
    }
      FUN_002e3500();
      break;

    case 1:
      temp_a0_3 = *((s8 *) (new_var + 4));
      if (temp_a0_3 != 0x26)
    {
      memcpy_00125740(temp_v0 + 0x6C, ((*((u8 **) (new_var + 0x78))) + (temp_a0_3 * 0xC)) + 0x258, 0xC);
    }
      break;

    case 7:
      temp_a0_4 = *((s8 *) (new_var + 4));
      if (temp_a0_4 != 0x26)
    {
      memcpy_00125740(temp_v0 + 0x6C, ((*((u8 **) (new_var + 0x78))) + (temp_a0_4 * 0xC)) + 0x258, 0xC);
    }
      FUN_003103b0();
      break;

  }

  FUN_002b6140();
  return temp_s5;
}
