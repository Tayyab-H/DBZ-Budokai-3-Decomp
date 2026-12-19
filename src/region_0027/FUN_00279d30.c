#include "m2c_prelude.h"

s32 FUN_0026d510();
void FUN_0026d8a0();
void FUN_00277310();
s32 query_render_animation_mask(s32 a, f32 b);
void request_audio_resource_on_route(s32 a, s32 b, s32 c);
void set_audio_route_gain(s32 a, f32 b);
void set_audio_route_state(s32 a, s32 b);
extern f32 D_004703BC;
extern u8 *D_0047080C;
extern f32 D_004E0618[];
extern void FUN_00279c80();

void FUN_00279d30(u8 *arg0)
{
  u8 *s1;
  s32 s0;
  u8 *v;
  void (*callback)();
  v = arg0;
  s1 = v + 0x30;
  s0 = -1;
  s0 &= query_render_animation_mask(*((s32 *) ((*((u8 **) ((*((u8 **) (D_0047080C + 0x28))) + 0x1C))) + 4)), ((f32) (*((s32 *) (D_0047080C + 0xA0)))) * D_004703BC);
  *((s32 *) (D_0047080C + 0xA0)) = (*((s32 *) (D_0047080C + 0xA0))) + 1;
  *((s32 *) (D_0047080C + 0x100)) = (*((s32 *) (D_0047080C + 0x100))) + 1;
  *((s32 *) (D_0047080C + 0x130)) = (*((s32 *) (D_0047080C + 0x130))) + 1;
  *((s32 *) (D_0047080C + 0x190)) = (*((s32 *) (D_0047080C + 0x190))) + 1;
  *((s32 *) (D_0047080C + 0xD0)) = (*((s32 *) (D_0047080C + 0xD0))) + 1;
  FUN_00277310();
  if (s0 == 0xFF)
  {
    if (FUN_0026d510())
    {
      *((s32 *) s1) = 0;
      callback = &FUN_00279c80;
      if ((&FUN_00279c80) == ((void *) 0))
      {
        callback = (void *) 0;
      }
      else
      {
        callback = &FUN_00279c80;
      }
      *((void (**)()) (v + 0x1C)) = callback;
      set_audio_route_gain(1, *D_004E0618);
      set_audio_route_state(1, 0);
      request_audio_resource_on_route(1, 0x210D8, 0);
      return;
    }
    FUN_0026d8a0();
    *((s32 *) (v + 0x1C)) = 0;
  }
}

