#include "m2c_prelude.h"
typedef struct { float x,y,z,w; } Vec;
typedef struct { float x,y,z,w; float extra[4]; } Sample;
typedef struct { float x,y,z,w; u8 rest[0x40]; } State;
void FUN_002f0960(void *);
void advance_render_animation_node(void *, float);
void append_render_queue_record(void *, u16, int);
void apply_render_position_vector(Vec *);
void collect_render_queue_records(void *);
void load_default_render_state_record(State *);
void pop_render_state_record(void);
void push_render_state_record(int);
void sample_render_track_c_from_segment_chain(void *, Sample *, int, float);
void update_render_state_record(State *);
extern Vec D_00458050;
extern u8 *D_0047096C;
void FUN_002f0bc0(u8 *arg0) {
  State state;
  Vec pos;
  Sample sample;
  s32 index;
  u16 id;
  u8 mode;
  u8 *record;
  u8 *node;
  u8 *context;
  node = *(u8 **)arg0;
  context = D_0047096C;
  if (node) {
    advance_render_animation_node(node, 1.0f);
    collect_render_queue_records(node);
  }
  mode = *(u8 *)(arg0 + 0x170);
  if (mode == 3) {
    id = *(u16 *)(arg0 + 0x124);
    record = *(u8 **)(arg0 + 0x94);
    if (id != 0xffff) {
      *(s16 *)(record + 0x18) = 3;
      append_render_queue_record(record, id, 3);
    }
  } else if (mode == 2) {
    FUN_002f0960(arg0);
  }
  node = *(u8 **)(arg0 + 0x98);
  if (node) {
    load_default_render_state_record(&state);
    push_render_state_record(0);
    pos = D_00458050;
    pos.x = 60.0f + *(float *)(arg0 + 0x11c);
    pos.y = 49.0f + *(float *)(arg0 + 0x120);
    apply_render_position_vector(&pos);
    advance_render_animation_node(node, 1.0f);
    collect_render_queue_records(node);
    pop_render_state_record();
  }
  node = *(u8 **)(arg0 + 0x9c);
  if (node) {
    index = *(u16 *)(arg0 + 0x126) + 15;
    load_default_render_state_record(&state);
    push_render_state_record(0);
    sample_render_track_c_from_segment_chain((*(void ***)(*(u8 **)(context + 0xc) + 0x1c))[index], &sample, -1, *(float *)(node + 0x10));
    state.x = sample.x;
    state.y = sample.y;
    state.z = sample.z;
    state.w = sample.w;
    update_render_state_record(&state);
    advance_render_animation_node(node, 1.0f);
    collect_render_queue_records(node);
    pop_render_state_record();
  }
}
