#include "m2c_prelude.h"

s32 FUN_0026d510();
void FUN_0026d530(s32, s32);
void FUN_0026d570(s32);
void FUN_0028dfc0(s32,s32,s32,s32,s32,s32,s32,s32,s32);
void request_audio_resource_on_route(s32,s32,s32);
void set_audio_route_gain(s32,f32);
void set_audio_route_state(s32,s32);
extern void FUN_002794d0();
extern void FUN_00279d30();
extern s32 D_00453270[];
extern u8 *D_0047080C;
extern f32 D_004E0618[];

void FUN_00278980(u8 *arg0)
{
  int new_var2;
  u8 *state;
  u8 new_var;
  s32 resource;
  u8 *p;
  void (*callback)();
  state = arg0 + 0x30;
  if ((*((s32 *) (arg0 + 0x34))) != 0)
  {
    p = D_0047080C;
    *((s32 *) (p + 0x98)) = 1;
    *((s32 *) (p + 0xA0)) = 0;
    p = D_0047080C;
    *((s32 *) (p + 0xF8)) = 6;
    *((s32 *) (p + 0x100)) = 0;
    p = D_0047080C;
    *((s32 *) (p + 0x128)) = 7;
    *((s32 *) (p + 0x130)) = 0;
    p = D_0047080C;
    *((s32 *) (p + 0xC8)) = 9;
    *((s32 *) (p + 0xD0)) = 0;
    *((s32 *) (D_0047080C + 0xD8)) = -1;
    FUN_0026d530(2, -1);
    *((s32 *) state) = 0x3C;
    set_audio_route_state(1, 1);
    FUN_0026d570(0);
    FUN_0028dfc0(6, 0, 0, 0, 0, 0, 0, 0, 0x1F);
    callback = &FUN_00279d30;
    if ((&FUN_00279d30) == ((void *) 0))
    {
      callback = (void *) 0;
    }
    *((void (**)()) (arg0 + 0x1C)) = callback;
  }
  else
  {
    new_var2 = 0;
    state = D_0047080C + 0xC8;
    *((s32 *) (state + 0x10)) = (FUN_0026d510() & 0xFF) + new_var2;
    FUN_0026d530(2, new_var2);
    resource = D_00453270[FUN_0026d510() & 0xFF];
    set_audio_route_gain(1, D_004E0618[new_var2]);
    set_audio_route_state(1, new_var2);
    request_audio_resource_on_route(1, resource | 0x20000, new_var2);
    callback = &FUN_002794d0;
    if ((&FUN_002794d0) == ((void *) new_var2))
    {
      callback = (void *) 0;
    }
    *((void (**)()) (arg0 + 0x1C)) = callback;
  }
}


