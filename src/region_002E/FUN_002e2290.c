#include "m2c_prelude.h"
#include "render_effect_sampler.h"
void FUN_00133b50(s32,s32);
void advance_render_animation_node(void *,float);
void collect_render_queue_records(void *);
void flush_render_queue_records(void);
void load_default_render_state_record(void *);
void pop_render_state_record(void);
void push_render_state_record(s32);
void sample_render_track_c_from_segment_chain(void *,void *,s32,float);
void sample_render_track_d_from_segment_chain(void *,void *,s32,float);
void set_resource_translation_context(s32,s32);
void update_render_state_record(void *);
extern s32 D_00470238,D_00470704,D_00470708,D_0047070C;
extern float D_004703BC;
typedef struct Node { char pad[16]; float time; } Node;
typedef struct Obj { s8 selected,p1,kind,p3,mode,oldmode; char pad[10]; Node *main; Node *nodes[2]; Node *extra; } Obj;
typedef struct Tracks { char pad[28]; void **tracks; } Tracks;
typedef struct Context { char pad[8]; Tracks *data; s32 resource; } Context;
extern Context *D_00470940;
void FUN_002e2290(Obj *obj)
{
  float state[20];
  float b[8];
  float a[8];
  float value;
  Context *ctx = D_00470940;
  Node *node;
  s32 i;
  s16 track;
  s16 extra;
  s32 j;
  s32 resource;
  flush_render_queue_records();
  FUN_00133b50(0, 0);
  resource = ctx->resource;
  D_00470704 = resource;
  D_0047070C = 0x6000;
  D_00470708 = 0;
  set_resource_translation_context(resource, 0x6000);
  D_00470238 = 0;
  node = obj->main;
  if (node)
  {
    advance_render_animation_node(node, 1.0f);
    collect_render_queue_records(node);
  }
  if (obj->mode != obj->oldmode)
  {
    obj->oldmode = obj->mode;
    for (j = 0; j < 2; j++)
    {
      if (obj->nodes[j])
      {
        obj->nodes[j]->time = D_004703BC;
      }
    }

  }
  load_default_render_state_record(state);
  push_render_state_record(0);
  for (i = 0; i < 2; i++)
  {
    node = obj->nodes[i];
    if (node)
    {
      switch (obj->mode)
      {
        case 0:
          return;

        case 1:
          track = (obj->kind) ? (0x25) : (0x1f);
          break;

        case 2:
          track = -1;
          break;

        case 3:
          track = (obj->kind) ? (0x27) : (0x20);
          break;

        case 4:
          track = (obj->kind) ? (0x26) : (0x1e);
          break;

      }

      if (track != (-1))
      {
        sample_render_track_c_from_segment_chain(ctx->data->tracks[track], b, -1, node->time);
        state[0] = b[0];
        state[1] = b[1];
        state[2] = b[2];
        state[3] = b[3];
        sample_render_track_d_from_segment_chain(ctx->data->tracks[track], &state[4], -1, node->time);
        sample_render_effect_scale_from_segment_chain(node->time, ctx->data->tracks[track], &state[12], -1);
      }
      push_render_state_record(0);
      if (obj->selected == i)
      {
        value = 1.0f;
      }
      else
      {
        value = 0.5f;
      }
      state[6] = value;
      state[5] = value;
      state[4] = value;
      update_render_state_record(state);
      advance_render_animation_node(node, 1.0f);
      pop_render_state_record();
      collect_render_queue_records(node);
    }
  }

  node = obj->extra;
  if (node)
  {
    extra = (obj->kind) ? (0x46) : (0x42);
    load_default_render_state_record(state);
    push_render_state_record(0);
    sample_render_track_c_from_segment_chain(ctx->data->tracks[extra + obj->selected], a, -1, 0.0f);
    state[0] = a[0];
    state[1] = a[1];
    state[2] = a[2];
    state[3] = a[3];
    update_render_state_record(state);
    advance_render_animation_node(node, 1.0f);
    collect_render_queue_records(node);
    pop_render_state_record();
  }
  pop_render_state_record();
}

