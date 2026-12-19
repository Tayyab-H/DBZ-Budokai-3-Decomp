#include "m2c_prelude.h"

M2C_UNK FUN_00119bf0();
M2C_UNK FUN_001ef730();
M2C_UNK FUN_001ef880();
void FUN_001efdb0(u8 *, u8 *);
M2C_UNK FUN_001f0790();
M2C_UNK FUN_001f07a0();
s32 FUN_0028dfc0(s32, s32, s32, s32, s32, s32, s32, void *, s32);
extern u8 D_004B4BC0[];
s32 allocate_pool_block();
M2C_UNK release_pool_block();
extern M2C_UNK D_0046F470[];
extern M2C_UNK D_00470840;
extern M2C_UNK D_004B4B40[];
extern void FUN_002e3980();
extern void FUN_002e3a50();

void FUN_002e36b0(u8 *arg0)
{
  unsigned int new_var4;
  M2C_UNK *new_var2;
  M2C_UNK *var_v1;
  s8 *new_var;
  M2C_UNK *var_v1_2;
  u8 *temp_s0;
  temp_s0 = ((u8 *) arg0) + 0x30;
  new_var = (s8 *) temp_s0;
  *((s32 *) (new_var + 0x28)) = allocate_pool_block(0xD680, new_var4 = 0, new_var2 = &(*D_0046F470), 0x1ED);
  *((s32 *) (new_var + 0x24)) = 1;
  FUN_001efdb0((u8 *)(u32)*((s32 *) (new_var + 0x28)), (u8 *)D_004B4B40);
  FUN_00119bf0(&D_00470840);
  FUN_001ef880(*((s32 *) (new_var + 0x28)), &D_00470840);
  FUN_001ef730(*((s32 *) (new_var + 0x28)));
  FUN_001f0790();
  if (FUN_0028dfc0(2, *((s32 *) (new_var + 0xC)), 0, *((s32 *) (new_var + 0x28)), *((s32 *) (new_var + 0x10)), *((s32 *) (new_var + 0x14)), 0, D_004B4BC0, 0x1F) != 0)
  {
    var_v1 = (M2C_UNK *) FUN_002e3980;
    if (((u8 *) FUN_002e3980) == ((u8 *) 0))
    {
      var_v1 = (u8 *) 0;
    }
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1;
    *((s32 *) (new_var + 0x18)) = 2;
    return;
  }
  release_pool_block(*((s32 *) (new_var + 0x28)));
  *((s32 *) (new_var + 0x28)) = 0;
  *((s32 *) (new_var + 0x18)) = 3;
  FUN_001f07a0();
  var_v1_2 = (M2C_UNK *) FUN_002e3a50;
  *((s32 *) (new_var + 0x2C)) = 0;
  *((M2C_UNK **)(arg0 + 0x1C)) = var_v1_2 == 0 ? 0 : var_v1_2;
}









