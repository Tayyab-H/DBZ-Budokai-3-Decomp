#include "m2c_prelude.h"
M2C_UNK FUN_002805b0();
M2C_UNK FUN_00280690();
M2C_UNK FUN_002b7930();
M2C_UNK FUN_002b7c40();
M2C_UNK FUN_002b96f0();
M2C_UNK FUN_002c0470();
M2C_UNK begin_fade_decrement_with_callbacks();
M2C_UNK dispatch_registered_resource_format();
M2C_UNK release_file_request();
M2C_UNK relocate_resource_graph();
M2C_UNK request_audio_resource_on_route();
void sample_render_track_c_from_segment_chain(void *, void *, s32, float);
void set_audio_route_gain(s32, float);
M2C_UNK set_audio_route_state();
M2C_UNK set_render_runtime_word_00470714();
M2C_UNK set_resource_translation_context();
extern s16 D_00455350[];
extern s32 D_0047010C, D_00470238, D_00470704, D_00470708, D_0047070C;
extern u8 *D_0047090C;
extern s8 D_004B4BEA[], D_004B4BEB[];
extern u8 D_004DFB19[];
extern s16 D_004E05F8[];
extern float D_004E0610[];
extern void FUN_002b8260(), FUN_002b89e0(), FUN_002b92e0();
typedef void (*Callback)();
typedef struct Actor { u8 pad[0x54]; s32 object; u8 pad58[5]; u8 state, index, count, pad60, phase, pad62[2], mode; u8 pad65[3]; float value; } Actor;
typedef struct State { u8 *r0; u8 *r1; void *data; s32 resource; } State;
#define FIELD(p,t,o) (*(t *)((s8 *)(p)+(o)))
void FUN_002b93d0(u8 *arg0)
{
  float sp50[8];
  void *cb;
  s32 index;
  s32 ok;
  s32 a;
  u8 mode;
  Actor *s1;
  State *s0;
  State *s3;
  s1 = *((Actor **) (((s8 *) arg0) + 0x30));
  s0 = (State *) D_0047090C;
  if ((*((s16 *) (((s8 *) (*((u8 **) (((s8 *) s0) + 4)))) + 4))) == 3)
  {
    s0->data = (void *) (*((s32 *) (((s8 *) s0->r0) + 0x54)));
    *((s32 *) (((s8 *) s0->r0) + 0x54)) = 0;
    release_file_request(s0->r0, 0);
    s0->resource = *((s32 *) (((s8 *) s0->r1) + 0x54));
    *((s32 *) (((s8 *) s0->r1) + 0x54)) = 0;
    release_file_request(s0->r1, 0);
    relocate_resource_graph(s0->data);
    dispatch_registered_resource_format(s0->resource);
    begin_fade_decrement_with_callbacks(-1, 0, 0);
    set_audio_route_gain(0, *D_004E0610);
    request_audio_resource_on_route(0, 0x210A6, 0);
    set_audio_route_state(0, 0);
    s3 = (State *) D_0047090C;
    if (*D_004E05F8)
    {
      set_render_runtime_word_00470714(1);
    }
    else
    {
      set_render_runtime_word_00470714(0);
    }
    a = s3->resource;
    D_00470704 = a;
    D_0047070C = 0x1000;
    D_00470708 = 0;
    set_resource_translation_context(a, 0x1000);
    D_00470238 = 0;
    FUN_002b7c40(s1);
    s1->phase = (s1->state = 1);
    s1->value = 35.0f;
    sample_render_track_c_from_segment_chain(*((void **) (((s8 *) (*((u8 **) (((s8 *) s0->data) + 0x1C)))) + 0x98)), sp50, -1, 0.0f);
    FUN_002c0470(s1->object, sp50);
    mode = s1->mode;
    switch (mode)
    {
      case 0:
        cb = FUN_002b92e0;
        *((Callback *)(arg0 + 0x1C)) = cb == 0 ? 0 : cb;
        break;

      case 1:
        FUN_00280690();
        FUN_002805b0(-1, -1);
        FUN_002b96f0();
        break;

      case 3:
        ok = 1;
        index = D_0047010C;
        if (*D_004B4BEB)
      {
        ok = 0;
      }
      else
      {
        if ((index < 11) && (D_004DFB19[D_00455350[index]] > 0))
        {
          ok = 0;
        }
      }
        if (ok)
      {
        s1->index = index;
        s1->count = (*D_004B4BEA) + 1;
        if (s1->count >= 12)
        {
          s1->count = 12;
        }
        s1->value = 35.0f;
        s1->state = 3;
        s1->phase = 7;
        FUN_002b7930(s1);
        cb = FUN_002b8260;
        *((Callback *)(arg0 + 0x1C)) = cb == 0 ? 0 : cb;
        break;
      }

      case 2:
        s1->index = D_0047010C;
        s1->count = *D_004B4BEA;
        s1->value = 35.0f;
        s1->state = 3;
        s1->phase = 7;
        FUN_002b7930(s1);
        cb = FUN_002b89e0;
        if (!cb)
      {
        cb = 0;
      }
        *((Callback *) (((s8 *) arg0) + 0x1C)) = cb;
        break;

    }

  }
}

