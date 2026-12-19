#include "m2c_prelude.h"

M2C_UNK FUN_00208f70();
M2C_UNK FUN_00284040();
M2C_UNK FUN_00284080();
M2C_UNK FUN_00284380();
extern f32 D_004703BC;
extern u8 *D_00470974;
extern u16 D_00492FCE[];
extern u16 D_00493086[];
extern s32 D_004DFAE8[];
extern void FUN_002fbd90();

void FUN_002fbe20(u8 *arg0)
{
  M2C_UNK *var_v1;
  int new_var2;
  u8 *new_var3;
  u8 *new_var5;
  int new_var4;
  int new_var6[2];
  u8 *temp_s0;
  u8 *temp_s1;
  unsigned short new_var7;
  u32 *new_var;
  new_var5 = arg0 + 0x30;
  temp_s1 = new_var5;
  *((s32 *) (((s8 *) arg0) + 0x38)) = (s32) ((*((s32 *) (((s8 *) arg0) + 0x38))) + 1);
  new_var3 = D_00470974;
  temp_s0 = ((u8 *) (*((s32 *) (((s8 *) new_var3) + 0x40)))) + 0x30;
  *((s32 *) (((s8 *) new_var3) + 0x294)) = (s32) ((*((s32 *) (((s8 *) new_var3) + 0x294))) + 1);
  FUN_00284380(new_var3);
  FUN_00208f70(*((s32 *) (((s8 *) temp_s0) + 8)));
  if ((((*D_00492FCE) | (new_var6[1] = *D_00493086)) & 0x4008) || (!((((f32) (*((s32 *) (((s8 *) temp_s1) + 8)))) * D_004703BC) <= 120.0f)))
  {
    *((s32 *) (((s8 *) temp_s0) + 0)) = (s32) ((*((s32 *) (((s8 *) temp_s0) + 0))) + 1);
    *((s32 *) (((s8 *) temp_s1) + 8)) = 0;
    new_var2 = *((u32 *) (((s8 *) D_00470974) + 0x58));
    FUN_00284080((*D_004DFAE8) + new_var2);
    new_var4 = *(new_var = (u32 *) (((s8 *) D_00470974) + (new_var6[0] = 0x58)));
    new_var7 = ((u16) ((*new_var) & 0xFF)) >> 0x1F;
    FUN_00284040((new_var4 / 100) + new_var7);
    var_v1 = (M2C_UNK *) (&FUN_002fbd90);
    if ((&FUN_002fbd90) == ((u8 *) 0)) var_v1 = 0;
    else var_v1 = (u8 *) (&FUN_002fbd90);
    *((M2C_UNK **) (((s8 *) arg0) + 0x1C)) = var_v1;
  }
}









