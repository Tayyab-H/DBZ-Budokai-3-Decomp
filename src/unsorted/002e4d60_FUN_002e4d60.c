#include "m2c_prelude.h"
void advance_render_animation_node(void *, float);
void collect_render_queue_records(void *);
void flush_render_queue_records(void);
void FUN_00133b50(int,int);
typedef struct MoviePresentation MoviePresentation;
void FUN_002e44a0(MoviePresentation *);
void FUN_002e4bf0(void *,s16);
void set_resource_translation_context(u8 *, s32);

void push_render_state_mask(int,int);
void pop_render_state_record(void);
void pop_render_state_mask(void);
void sample_render_track_c_from_segment_chain(f32, void *, void *, s32);
void sample_render_track_d_from_segment_chain(f32, void *, void *, s32);
void sample_render_effect_scale_from_segment_chain(f32, void *, void *, s32);
extern s32 D_00470238,D_00470708,D_0047070C;
extern u8 *D_00470704;
extern f32 D_004703BC;
typedef struct { float x,y,z,w; } Vector;
typedef struct { u128 a,b; } Pair;
typedef struct { Vector d,e; } Tail;
typedef struct { Vector a; Pair pair; Tail tail; } Record;
typedef union { Record full; struct { float c[4]; float d[8]; float scale[8]; } parts; } State;
void load_default_render_state_record(Record *);
typedef struct { u128 b, c; } StackPair;
typedef struct { Vector a; StackPair pair; Vector d, e; } RenderStateRecord;
void push_render_state_record(const RenderStateRecord *);
void update_render_state_record(Record *);
typedef char verify_render_record_size[sizeof(Record) == 0x50 ? 1 : -1];
void FUN_002e4d60(u8 *arg0)
{
  State state;
  u8 *nodes[4] = {0};
  float sample[8];
  u8 *ctx;
  u8 *node;
  int i;
  int track;
  nodes[0] = *((u8 **) (arg0 + 0x14));
  nodes[1] = *((u8 **) (arg0 + 0x18));
  nodes[2] = *((u8 **) (arg0 + 0x1c));
  nodes[3] = *((u8 **) (arg0 + 0x24));
  ctx = *((u8 **) (arg0 + 4));
  D_00470704 = ctx;
  D_0047070C = 0x7000;
  D_00470708 = 0;
  set_resource_translation_context(ctx, 0x7000);
  D_00470238 = 0;
  node = *((u8 **) (arg0 + 0x10));
  if (node)
  {
    advance_render_animation_node(node, 1.0f);
    collect_render_queue_records(node);
  }
  flush_render_queue_records();
  FUN_00133b50(0, 0);
  ctx = *((u8 **) (arg0 + 4));
  D_00470704 = ctx;
  D_0047070C = 0x7000;
  D_00470708 = 0;
  set_resource_translation_context(ctx, 0x7000);
  D_00470238 = 0;
  for (i = 0; i < 4; i++)
  {
    node = nodes[i];
    if (node)
    {
      advance_render_animation_node(node, 1.0f);
      collect_render_queue_records(node);
    }
  }

  node = *((u8 **) (arg0 + 0x20));
  if (arg0[0xf4] != arg0[0xf5])
  {
    arg0[0xf5] = arg0[0xf4];
    if (node)
    {
      *((float *) (node + 0x10)) = D_004703BC;
    }
  }
  if (node)
  {
    load_default_render_state_record(&state.full);
    push_render_state_record(0);
    switch (arg0[0xf4])
    {
      case 1:
        track = 0x17;
        break;

      case 2:

      case 3:

      case 4:
        track = 0x18;
        break;

      case 5:
        track = 0x19;
        break;

      case 6:
        track = 0x1a;
        break;

      default:
        track = -1;
        break;

    }

    if (track != (-1))
    {
      sample_render_track_c_from_segment_chain(*(f32 *)(node + 0x10), ((void **)*(u8 **)(*(u8 **)arg0 + 0x1C))[track], sample, -1);
      state.parts.c[0] = sample[0];
      state.parts.c[1] = sample[1];
      state.parts.c[2] = sample[2];
      state.parts.c[3] = sample[3];
      sample_render_track_d_from_segment_chain(*(f32 *)(node + 0x10), ((void **)*(u8 **)(*(u8 **)arg0 + 0x1C))[track], state.parts.d, -1);
      sample_render_effect_scale_from_segment_chain(*(f32 *)(node + 0x10), ((void **)*(u8 **)(*(u8 **)arg0 + 0x1C))[track], state.parts.scale, -1);
    }
    update_render_state_record(&state.full);
    push_render_state_mask(0, -1);
    advance_render_animation_node(node, 1.0f);
    collect_render_queue_records(node);
    pop_render_state_record();
    pop_render_state_mask();
  }
  if (arg0[0xf4] < 5)
  {
    set_resource_translation_context(*((u8 **) (arg0 + 4)), 0x7000);
    for (i = 0; i < arg0[0xf3]; i++)
    {
      FUN_002e4bf0(arg0, (s16) i);
    }

    FUN_002e44a0((MoviePresentation *)arg0);
  }
}
