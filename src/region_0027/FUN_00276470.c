#include "m2c_prelude.h"

s32 FUN_0026d510(void);
void FUN_0026d6a0(void);
void FUN_00274120(void);
s32 query_render_animation_mask(s32, f32);
void request_audio_resource_on_route(s32, s32, s32);
void set_audio_route_gain(s32, f32);
void set_audio_route_state(s32, s32);
extern f32 D_004703BC;
extern u8 *D_00470808;
extern f32 D_004E0618[];
extern void FUN_002763b0();

void FUN_00276470(u8 *arg0)
{
  u8 *state;
  u8 *render;
  s32 mask;
  void (*callback)();
  state = arg0 + 0x30;
  *((s32 *) (D_00470808 + 0x1D4)) += 1;
  *((s32 *) (D_00470808 + 0x204)) += 1;
  *((s32 *) (D_00470808 + 0x234)) += 1;
  *((s32 *) (D_00470808 + 0x264)) += 1;
  *((s32 *) (D_00470808 + 0x294)) += 1;
  *((s32 *) (D_00470808 + 0x2C4)) += 1;
  *((s32 *) (D_00470808 + 0x3B4)) += 1;
  FUN_00274120();
  mask = -1;
  render = *((u8 **) (D_00470808 + 0x28));
  mask &= query_render_animation_mask((*((s32 **) (render + 0x1C)))[*((s32 *) (D_00470808 + 0x1CC))], ((f32) (*((s32 *) (D_00470808 + 0x1D4)))) * D_004703BC);
  mask &= query_render_animation_mask((*((s32 **) (render + 0x1C)))[*((s32 *) (D_00470808 + 0x22C))], ((f32) (*((s32 *) (D_00470808 + 0x234)))) * D_004703BC);
  if (mask == 0xFF)
  {
    if (FUN_0026d510() != 0)
    {
      callback = &FUN_002763b0;
      *((s32 *) state) = 0;
      if ((&FUN_002763b0) == ((void *) 0))
      {
        callback = (void *) 0;
      }
      else
      {
        callback = &FUN_002763b0;
      }
      *((void (**)()) (arg0 + 0x1C)) = callback;
      set_audio_route_gain(1, *D_004E0618);
      set_audio_route_state(1, 0);
      request_audio_resource_on_route(1, 0x210D8, 0);
    }
    else
    {
      FUN_0026d6a0();
      *((void (**)()) (arg0 + 0x1C)) = (void *) 0;
    }
  }
}


