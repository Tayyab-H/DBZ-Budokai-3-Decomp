#include "m2c_prelude.h"

#include "selection_menu_task.h"
void FUN_002c0470(s32, void *);
void FUN_002c0490(s32, s32);
s32 request_audio_resource_on_route(s32, s32, s32);
void sample_render_track_c_from_segment_chain(s32, void *, s32, f32);
void set_audio_route_gain(s32, f32);
void set_audio_route_state(s32, s32);
extern f32 D_004E0618[];

typedef struct { f32 v[8]; } Vec4;

void FUN_00266070(u8 *arg0)
{
  Vec4 sp30;
  void *var_v1;
  f32 t;
  u8 *s1 = *(u8 **)(arg0 + 0x34);
  FUN_00265800((SelectionMenuState *)s1);
  if ((*(f32 *)(s1 + 0x34) -= 1.0f) <= 0.0f)
  {
    sample_render_track_c_from_segment_chain(*(s32 *)(*(u8 **)(*(u8 **)s1 + 0x1C) + 0x1B4), &sp30, -1, 0.0f);
    FUN_002c0470(*(s32 *)(s1 + 0x4C), &sp30);
    FUN_002c0490(*(s32 *)(s1 + 0x4C), 0);
    *(s32 *)(s1 + 0x50) = request_audio_resource_on_route(1, 0x210E9, 0);
    set_audio_route_gain(*(s32 *)(s1 + 0x50), D_004E0618[0]);
    set_audio_route_state(*(s32 *)(s1 + 0x50), 0);
    var_v1 = (void *)FUN_00265bf0;
    *(s8 *)(s1 + 0x54) = 0;
    if (var_v1 == 0)
      var_v1 = 0;
    *(void **)(arg0 + 0x1C) = var_v1;
  }
}
