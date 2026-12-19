#include "m2c_prelude.h"
typedef struct Obj_002E6420_a0 Obj_002E6420_a0;
typedef struct Obj_002E6420_a0_30 Obj_002E6420_a0_30;

struct Obj_002E6420_a0 {
    u8 pad_0[0x1c];
    void * unk_1C;
    u8 pad_20[0x10];
    Obj_002E6420_a0_30 * unk_30;
};

struct Obj_002E6420_a0_30 {
    s8 * unk_0;
    u8 pad_4[0x4];
    void * unk_8;
    u8 pad_C[0x1c];
    s8 * unk_28;
    f32 unk_2C;
    u8 pad_30[0x9c];
    u8 unk_CC;
    u8 pad_CD[0x3f];
    f32 unk_10C;
    s32 unk_110;
};

typedef struct { s32 v[3]; } Tbl3;

void FUN_002c0470(void *, void *);
void FUN_002c0490(void *, s32);
void FUN_002e4d60(void *);
u32 advance_pseudorandom_state(s32);
void append_render_queue_record(void *);
void enqueue_render_graph_record(void *, s32);
s32 request_audio_resource_on_route(s32, s32, s32, void *);
void sample_render_track_c_from_segment_chain(s32, f32, void *, s32);
void set_audio_route_gain(s32, f32);
void set_audio_route_state(s32, s32);
extern Tbl3 D_00456D98;
extern f32 D_004703BC;
extern f32 D_004E0618[];
extern void FUN_002e6280();

void FUN_002e6420(Obj_002E6420_a0 *arg0)
{
  s32 buf[8];
  Tbl3 tbl;
  Obj_002E6420_a0_30 *s0;
  f32 f;
  s8 *a0;
  void *v1;
  u32 r;
  s0 = arg0->unk_30;
  FUN_002e4d60(s0);
  f = s0->unk_10C - D_004703BC;
  s0->unk_10C = f;
  if (!(f < 0.0f))
  {
    f32 g = f / 50.0f;
    s0->unk_2C = g;
    *(f32 *)(s0->unk_28 + 0x5C) = g;
    append_render_queue_record(s0->unk_28);
    return;
  }
  a0 = s0->unk_28;
  if (a0 != 0)
  {
    enqueue_render_graph_record(a0, 0);
    s0->unk_28 = 0;
  }
  sample_render_track_c_from_segment_chain(*(s32 *)(*(s8 **)(s0->unk_0 + 0x1C) + 0x12C), 0.0f, buf, -1);
  FUN_002c0470(s0->unk_8, buf);
  r = advance_pseudorandom_state(0x20) % 3U;
  s0->unk_CC = r + 0x11;
  FUN_002c0490(s0->unk_8, s0->unk_CC);
  tbl = D_00456D98;
  s0->unk_110 = request_audio_resource_on_route(1, tbl.v[r] | 0x20000, 0, &tbl);
  set_audio_route_gain(s0->unk_110, *D_004E0618);
  set_audio_route_state(s0->unk_110, 0);
  v1 = &FUN_002e6280;
  if (v1 == 0)
    v1 = 0;
  arg0->unk_1C = v1;
  return;
}
