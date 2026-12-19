#include "m2c_prelude.h"
u8 *acquire_render_record_buffer(s32, f32);
void prepare_and_render_timeline_record(s32, f32);
M2C_UNK enqueue_render_graph_record(),load_default_render_state_record(),pop_render_state_record(),push_render_state_record(),queue_zbuf_register_update(),render_record_if_active(),set_resource_translation_context();
s32 update_render_state_token_pair();
extern s32 D_00470238;
extern f32 D_004703BC;
extern u8 *D_00470704;
extern s32 D_00470708,D_0047070C;
extern u8 *D_00470930;
typedef struct {u8 pad[28]; s32 *records;} Resource;
typedef struct {u8 pad[12]; Resource *resource; u8 *context; u8 *base; s32 translation,mode,ticks,index;} Scene;
#define AT(p,t,o) (*(t *)((u8 *)(p)+(o)))
void update_scene_runtime_mode_rendering(void)
{
  f32 h;
  u8 *new_var3;
  Scene *s;
  s32 idx2;
  f32 w;
  f32 new_var2;
  f32 alpha;
  s32 mode;
  u8 *root = D_00470930;
  u8 *new_var4;
  u8 *new_var;
  s32 ctx;
  s32 a1;
  s32 idx;
  u8 *a0;
  u8 *r;
  u8 *base;
  u8 *entry;
  mode = *((s32 *) (root + 0x4c));
  s = (Scene *) (root + 0x30);
  if ((mode >= 3) && (mode < 6))
  {
    if (mode < 5)
    {
      idx2 = 0;
      idx = 3;
      alpha = 1.0f;
    }
    else
    {
      idx2 = 1;
      idx = 4;
      alpha = 1.0f - ((((f32) s->ticks) * D_004703BC) / 10.0f);
      if (alpha < 0.0f)
      {
        alpha = 0.0f;
      }
    }
    a1 = s->translation;
    a0 = s->context;
    D_00470704 = a0;
    D_0047070C = a1;
    D_00470708 = 0;
    set_resource_translation_context(a0, a1);
    D_00470238 = 0;
    queue_zbuf_register_update(0, 1);
    ctx = update_render_state_token_pair(0, 0x30000);
    push_render_state_record(0);
    load_default_render_state_record(0);
    prepare_and_render_timeline_record(s->resource->records[idx], ((f32) s->ticks) * D_004703BC);
    prepare_and_render_timeline_record(s->resource->records[idx2], ((f32) s->ticks) * D_004703BC);
    if (s->mode >= 4)
    {
      a0 = s->base;
      a1 = s->translation + 0x10;
      D_00470704 = a0;
      D_0047070C = a1;
      D_00470708 = 0;
      set_resource_translation_context(a0, a1);
      D_00470238 = 0;
      r = acquire_render_record_buffer(s->resource->records[2], 0.0f);
      *((s16 *) (((u8 *) r) + 0x18)) = s->index;
      base = s->base;
      entry = base + (*((s32 *) (((u8 *) ((u8 *)((u32)(*((s32 *)(base + 0x14))) + (u32)base))) + ((s->index - (*((s32 *) (((u8 *) base) + 0x18)))) * 4))));
      w = (f32) (*((s16 *) (((u8 *) entry) + 0x10)));
      new_var2 = (f32) (*((s16 *) (((u8 *) entry) + 0x12)));
      h = new_var2;
      *((f32 *) (((u8 *) r) + 0x30)) = (-w) / 2.0f;
      new_var = (u8 *) r;
      *((f32 *) (new_var + 0x34)) = (-h) / 2.0f;
      *((f32 *) (new_var + 0x38)) = w / 2.0f;
      *((f32 *) (((u8 *) r) + 0x3c)) = h / 2.0f;
      *((s32 *) (new_var + 0x40)) = 0x3f000000;
      *((s32 *) (new_var + 0x44)) = 0x3f000000;
      *((f32 *) (new_var + 0x48)) = 0.5f + w;
      *((f32 *) (new_var + 0x4c)) = 0.5f + h;
      *((f32 *) (new_var + 0x5c)) = alpha;
      render_record_if_active(r);
      enqueue_render_graph_record(r, 1);
    }
    pop_render_state_record();
    update_render_state_token_pair(0, ctx);
    queue_zbuf_register_update(0, 0);
  }
}




