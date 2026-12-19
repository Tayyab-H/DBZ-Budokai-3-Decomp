#include "m2c_prelude.h"

void FUN_00131d00(void *, s32, f32, f32);
M2C_UNK FUN_002a2890();
void fill_default_view_projection_parameters(void *);
void initialize_view_transform_parameters(void *, s32);
extern f32 D_00455924[][7];
extern s8 D_00511450[];
extern s32 D_005AB800[];
extern s32 D_005AB804[];
extern s32 D_005AB808[];
extern s32 D_005AB80C[];
extern s32 D_005AB838[];
extern M2C_UNK D_005AB840[];
extern f32 D_005AB8C8[];
extern s32 D_005AB8CC[];

void FUN_002a2aa0(u8 *arg0, u8 *arg1)
{
  f32 temp_f22;
  f32 temp_f21;
  f32 temp_f20;
  s32 index;
  f32 *temp_v1;
  temp_v1 = *(f32 **)(arg1 + 0x2C);
  index = *D_00511450;
  temp_f22 = temp_v1[1];
  temp_f21 = temp_v1[0];
  temp_f20 = D_00455924[index][0];
  initialize_view_transform_parameters(D_005AB800, index);
  *D_005AB800 = 0;
  *D_005AB80C = 0x3F800000;
  *D_005AB804 = 0;
  *D_005AB808 = 0;
  *D_005AB838 |= 1;
  fill_default_view_projection_parameters(D_005AB840);
  FUN_00131d00(D_005AB840, 0, temp_f22, temp_f20);
  *D_005AB8C8 = temp_f21;
  *D_005AB8CC = 0;
  *(M2C_UNK (**)(u8 *, u8 *))(arg0 + 0x10) = FUN_002a2890;
  FUN_002a2890(arg0, arg1);
}
