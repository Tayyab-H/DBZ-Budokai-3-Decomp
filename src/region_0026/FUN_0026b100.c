#include "m2c_prelude.h"
void FUN_00269b90(void);
void FUN_00269cc0(void);
void FUN_00276ab0(void);
s32 query_render_animation_mask(s32, f32);
void request_audio_resource_on_route(s32, s32, s32);
void set_audio_route_gain(s32, f32);
void set_audio_route_state(s32, s32);
extern s32 D_00452EE8[];
extern f32 D_004703BC;
extern u8 *D_004707E0;
extern f32 D_004E0618[];
extern void FUN_0026a680(u8 *);

void FUN_0026b100(u8 *arg0)
{
  u8 *state;
  u8 *model;
  s32 mask;
  void (*callback)(u8 *);
  u8 *global;
  state = arg0 + 0x30;
  FUN_00269b90();
  FUN_00269cc0();
  mask = -1;
  model = *((u8 **) (D_004707E0 + 0x24));
  mask &= query_render_animation_mask(*((s32 *) ((*((u8 **) (model + 0x1C))) + ((*((s32 *) (D_004707E0 + 0xF0))) * 4))), ((f32) (*((s32 *) (D_004707E0 + 0xF8)))) * D_004703BC);
  mask &= query_render_animation_mask(*((s32 *) ((*((u8 **) (model + 0x1C))) + ((*((s32 *) (D_004707E0 + 0x210))) * 4))), ((f32) (*((s32 *) (D_004707E0 + 0x218)))) * D_004703BC);
  if (mask == 0xFF)
  {
    global = D_004707E0;
    *((s32 *) (global + 0x15C)) = 0;
    *((s32 *) (global + 0x158)) = 0;
    global = D_004707E0;
    *((s32 *) (global + 0x1C0)) = 10;
    global = D_004707E0;
    *((s32 *) (global + 0x190)) = 10;
    *((s32 *) (global + 0x188)) = 0;
    mask = *D_00452EE8;
    set_audio_route_gain(1, *D_004E0618);
    set_audio_route_state(1, 0);
    request_audio_resource_on_route(1, mask | 0x20000, 0);
    *((s32 *) state) = 0;
    *((s32 *) (state + 8)) = *((s32 *) (D_004707E0 + 0x50));
    *((s32 *) (state + 0xC)) = 3;
    FUN_00276ab0();
    if (FUN_0026a680 == 0)
      callback = 0;
    else
      callback = FUN_0026a680;
    *((void (**)(u8 *)) (arg0 + 0x1C)) = callback;
  }
}

