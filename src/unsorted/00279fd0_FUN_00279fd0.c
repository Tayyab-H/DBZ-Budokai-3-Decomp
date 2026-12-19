#include "m2c_prelude.h"

s32 FUN_0026d510();
M2C_UNK FUN_0026d570();
M2C_UNK FUN_0026d610();
u8 * FUN_002c0510();
M2C_UNK dispatch_registered_resource_format();
M2C_UNK release_file_request();
M2C_UNK request_audio_resource_on_route();
M2C_UNK set_audio_route_gain(s32 arg0, f32 arg1);
M2C_UNK set_audio_route_state();
extern u8 *D_0047080C;
extern f32 D_004E0618[];
extern void FUN_00279cd0();
extern void FUN_00279e60();

void FUN_00279fd0(u8 *arg0)
{
  u8 *new_var2;
  M2C_UNK *var_v0;
  M2C_UNK *var_v1;
  s32 new_var3[2];
  s32 *timer = (s32 *)(arg0 + 0x30);
  void *new_var;
  u8 *temp_v1;
  u8 *new_var6;
  unsigned long long new_var5;
  if ((*((s16 *) (((s8 *) (*((u8 **) (((s8 *) D_0047080C) + 0xC)))) + 4))) == 3)
  {
    new_var3[1] = 0;
    new_var3[0] = 0;
    do
    {
      temp_v1 = D_0047080C + new_var3[0];
      *((s32 *) (((s8 *) temp_v1) + 0x10)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) temp_v1) + 0)))) + 0x40)));
      *((s32 *) (((s8 *) (*(var_v0 = D_0047080C + new_var3[0]))) + 0x40)) = 0;
      var_v0 = D_0047080C + new_var3[0];
      release_file_request(*var_v0, 0);
      var_v1 = D_0047080C + new_var3[0];
      *var_v1 = 0;
      dispatch_registered_resource_format(*((s32 *) (((s8 *) (*((u8 **) (((s8 *) (D_0047080C + new_var3[0])) + 0x10)))) + 0x50)));
      FUN_0026d610(*((s32 *) (((s8 *) (D_0047080C + new_var3[0])) + 0x10)));
      new_var3[1] += 1;
      new_var3[0] += 4;
    }
    while (new_var3[1] < 4);
    *((s32 *) (((s8 *) D_0047080C) + 0x28)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) D_0047080C) + 0x10)))) + 0x50)));
    *((s32 *) (((s8 *) D_0047080C) + 0x2C)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) D_0047080C) + 0x14)))) + 0x50)));
    *((s32 *) (((s8 *) D_0047080C) + 0x30)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) D_0047080C) + 0x18)))) + 0x50)));
    *((s32 *) (((s8 *) D_0047080C) + 0x34)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) D_0047080C) + 0x1C)))) + 0x50)));
    *((u8 **) (((s8 *) (new_var6 = D_0047080C)) + 0x24)) = FUN_002c0510(*((s32 *) (((s8 *) D_0047080C) + 0x34)), 0x3010, 0);
    new_var2 = D_0047080C;
    *((s16 *) (((s8 *) (*((u8 **) (((s8 *) new_var2) + 0x24)))) + 0x3A)) = 3;
    if (FUN_0026d510(new_var6) != 0)
    {
      var_v0 = &FUN_00279cd0;
      *timer = 0;
      *((M2C_UNK **)(arg0 + 0x1C)) = var_v0 == 0 ? 0 : var_v0;
      set_audio_route_gain(1, D_004E0618[0]);
      set_audio_route_state(1, 0);
      request_audio_resource_on_route(1, 0x210BB, 0);
      return;
    }
    FUN_0026d570(1);
    var_v1 = &FUN_00279e60;
    *((M2C_UNK **)(arg0 + 0x1C)) = var_v1 == 0 ? 0 : var_v1;
  }
}














