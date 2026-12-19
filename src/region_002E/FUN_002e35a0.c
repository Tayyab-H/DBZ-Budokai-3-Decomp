#include "m2c_prelude.h"

M2C_UNK FUN_00119bf0();
M2C_UNK FUN_001ef730();
M2C_UNK FUN_001ef880();
void FUN_001efdb0(u8 *, u8 *);
M2C_UNK FUN_001f0790();
M2C_UNK FUN_001f07a0();
s32 FUN_0028dfc0();
s32 allocate_pool_block();
M2C_UNK release_pool_block();
extern M2C_UNK D_0046F470[];
extern M2C_UNK D_00470840;
extern M2C_UNK D_004B4B40[];
extern M2C_UNK D_004B4BC0[];
extern void FUN_002e3980();
extern void FUN_002e3a50();

void FUN_002e35a0(u8 *arg0)
{
  u8 *temp_s0;
  u8 *var_v1;
  u8 *var_v0;
  temp_s0 = arg0 + 0x30;
  *((s32 *) (temp_s0 + 0x28)) = allocate_pool_block(0xD680, 0, D_0046F470, 0x233);
  *((s32 *) (temp_s0 + 0x24)) = 1;
  FUN_001efdb0((u8 *)(u32)*((s32 *) (temp_s0 + 0x28)), (u8 *)D_004B4B40);
  FUN_00119bf0(&D_00470840);
  FUN_001ef880(*((s32 *) (temp_s0 + 0x28)), &D_00470840);
  FUN_001ef730(*((s32 *) (temp_s0 + 0x28)));
  FUN_001f0790();
  if (FUN_0028dfc0(4, *((s32 *) (temp_s0 + 0xC)), 0, *((s32 *) (temp_s0 + 0x28)), *((s32 *) (temp_s0 + 0x10)), *((s32 *) (temp_s0 + 0x14)), 0, D_004B4BC0, 0x1F) > 0)
  {
    var_v1 = (u8 *) FUN_002e3980;
    if (FUN_002e3980 == 0)
    {
      var_v1 = 0;
    }
    *((void **) (arg0 + 0x1C)) = var_v1;
    *((s32 *) (temp_s0 + 0x18)) = 2;
    return;
  }
  release_pool_block(*((s32 *) (temp_s0 + 0x28)));
  *((s32 *) (temp_s0 + 0x28)) = 0;
  *((s32 *) (temp_s0 + 0x18)) = 3;
  *((s32 *) (temp_s0 + 0x2C)) = 0;
  var_v0 = (u8 *) FUN_002e3a50;
  if (FUN_002e3a50 == 0)
  {
    var_v0 = 0;
  }
  *((void **) (arg0 + 0x1C)) = var_v0;
  FUN_001f07a0();
}
