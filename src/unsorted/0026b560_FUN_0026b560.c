#include "m2c_prelude.h"

void FUN_00269b90(void);
void FUN_00269cc0(void);
u32 query_render_animation_mask(void *, f32);
s32 request_audio_resource_on_route(s32, u32, s32);
void set_audio_route_gain(s32, f32);
void set_audio_route_state(s32, char);
extern s32 D_00452EE4[];
extern s32 D_00452EE8[];
extern s32 D_00452EEC[];
extern f32 D_004703BC;
extern u8 *D_004707E0;
extern f32 D_004E0618[];
extern void FUN_0026a680(u8 *);

void FUN_0026b560(u8 *arg0)
{
  u8 *state;
  u8 *model;
  u32 mask;
  void (*callback)(u8 *);
  u8 *global;
  state = arg0 + 0x30;
  FUN_00269b90();
  FUN_00269cc0();
  mask = ~0U;
  model = *((u8 **) (D_004707E0 + 0x24));
  mask &= query_render_animation_mask(*((void **) ((*((u8 **) (model + 0x1C))) + ((*((s32 *) (D_004707E0 + 0xF0))) * 4))), ((f32) (*((s32 *) (D_004707E0 + 0xF8)))) * D_004703BC);
  mask &= query_render_animation_mask(*((void **) ((*((u8 **) (model + 0x1C))) + ((*((s32 *) (D_004707E0 + 0x210))) * 4))), ((f32) (*((s32 *) (D_004707E0 + 0x218)))) * D_004703BC);
  if (mask == 0xFFU)
  {
    global = D_004707E0;
    switch (*((s32 *) (global + 0x54)))
    {
      case 0:
        *((s32 *) (global + 0x1C0)) = 9;
        {
          u8 *mode = D_004707E0 + 0x188;
          *((s32 *) (mode + 8)) = 9;
          *((s32 *) mode) = 0;
        }
        mask = *D_00452EE4;
        set_audio_route_gain(1, *D_004E0618);
        set_audio_route_state(1, 0);
        request_audio_resource_on_route(1, mask | 0x20000U, 0);
        break;
      case 1:
        *((s32 *) (global + 0x1C0)) = 10;
        {
          u8 *mode = D_004707E0 + 0x188;
          *((s32 *) (mode + 8)) = 10;
          *((s32 *) mode) = 0;
        }
        mask = *D_00452EE8;
        set_audio_route_gain(1, *D_004E0618);
        set_audio_route_state(1, 0);
        request_audio_resource_on_route(1, mask | 0x20000U, 0);
        break;
      case 2:
        *((s32 *) (global + 0x1C0)) = 11;
        {
          u8 *mode = D_004707E0 + 0x188;
          *((s32 *) (mode + 8)) = 11;
          *((s32 *) mode) = 0;
        }
        mask = *D_00452EEC;
        set_audio_route_gain(1, *D_004E0618);
        set_audio_route_state(1, 0);
        request_audio_resource_on_route(1, mask | 0x20000U, 0);
        break;
    }
    *((s32 *) state) = 0;
    *((s32 *) (state + 8)) = *((s32 *) (D_004707E0 + 0x54));
    *((s32 *) (state + 0xC)) = 3;
    if (FUN_0026a680 == 0)
      callback = 0;
    else
      callback = FUN_0026a680;
    *((void (**)(u8 *)) (arg0 + 0x1C)) = callback;
  }
}
