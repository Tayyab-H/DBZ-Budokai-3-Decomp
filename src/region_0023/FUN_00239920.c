#include "m2c_prelude.h"
s32 FUN_0021c3d0(s32);
s32 FUN_0021c400(s32);
typedef struct GalleryGlyph GalleryGlyph;
void FUN_00238790(GalleryGlyph **,s32,s32,s32,f32);
void build_render_record_from_timeline(const void *,void *,f32);
void load_default_render_state_record(s32);
void pop_render_state_record(void);
void push_render_state_record(s32);
void retire_tcb_record(void *);
void set_resource_translation_context(u8 *,s32);
extern u8 *D_0046FDFC;
extern s32 D_00470238;
extern u8 *D_00470570;
extern u8 *D_00470704;
extern s32 D_00470708,D_0047070C;
extern f32 D_00470710;
extern void FUN_00239200(void *);
typedef struct Obj Obj;
extern void FUN_00239720(Obj *);
typedef struct Task Task;
typedef struct State {
 f32 time;
 s32 flags;
 s32 index;
 GalleryGlyph *data[3];
 u8 *record;
 Task *child;
} State;
struct Task {u8 pad0[0x1C]; void *callback; u8 pad20[0x10]; State state;};
extern void FUN_00239480(u8 *);
extern void FUN_00239110(void *);
typedef struct {u8 pad0[0x1C]; const void **entries;} Timeline;
typedef struct {u8 pad0[0xE84]; u8 *resource; Timeline *timeline;} Scene;
void FUN_00239920(Task *task)
{
  u8 *result;
  Scene *base;
  Task *child;
  u8 *resource;
  void *callback;
  if ((*((s32 *) (D_00470570 + 0x88EC))) != 0)
  {
    return;
  }
  {
    State *s = &task->state;
    result = (u8 *) FUN_0021c400(FUN_0021c3d0(task->state.flags));
    s->time += D_00470710;
    {
      s32 count;
      if ((*((s32 *) (result + 0xC))) > (1000 - 1))
      {
        count = 999;
      }
      else
      {
        count = *((s32 *) (result + 0x14));
      }
      s->index = count;
    }
    if (!(s->time < 7.0f))
    {
      if (FUN_00239720 == 0)
      {
        callback = 0;
      }
      else
      {
        callback = (void *) FUN_00239720;
      }
      task->callback = callback;
      child = s->child;
      if (FUN_00239200 == 0)
      {
        callback = 0;
      }
      else
      {
        callback = (void *) FUN_00239200;
      }
      child->callback = callback;
      s->time = 0.0f;
      base = (Scene *) D_0046FDFC;
      resource = base->resource;
      D_00470704 = resource;
      D_0047070C = 0x04010000;
      D_00470708 = 0;
      set_resource_translation_context(resource, 0x04010000);
      D_00470238 = 0;
      push_render_state_record(0);
      load_default_render_state_record(0);
      FUN_00238790(s->data, s->flags, s->index, 1, s->time);
      if (s->flags & 1)
      {
        pop_render_state_record();
      }
      if (s->record)
      {
        *((s32 *) (s->record + 4)) ^= 1;
        push_render_state_record(0);
        {
          Timeline *timeline = base->timeline;
          s32 flags = s->flags;
          u8 *record = s->record;
          const void **entries = timeline->entries;
          u32 index = (((u32) flags) * 3) + 0x3B;
          build_render_record_from_timeline(entries[index], record, s->time);
        }
        pop_render_state_record();
      }
      if (!(s->flags & 1))
      {
        pop_render_state_record();
      }
      return;
    }
    if (!((*((s32 *) result)) & 1))
    {
      if (FUN_00239480 == 0)
      {
        callback = 0;
      }
      else
      {
        callback = (void *) FUN_00239480;
      }
      task->callback = callback;
      child = s->child;
      if (FUN_00239110 == 0)
      {
        callback = 0;
      }
      else
      {
        callback = (void *) FUN_00239110;
      }
      child->callback = callback;
      s->time = 0.0f;
      base = (Scene *) D_0046FDFC;
      resource = base->resource;
      D_00470704 = resource;
      D_0047070C = 0x04010000;
      D_00470708 = 0;
      set_resource_translation_context(resource, 0x04010000);
      D_00470238 = 0;
      push_render_state_record(0);
      load_default_render_state_record(0);
      FUN_00238790(s->data, s->flags, s->index, 2, s->time);
      if (s->flags & 1)
      {
        pop_render_state_record();
      }
      if (s->record)
      {
        *((s32 *) (s->record + 4)) ^= 1;
        push_render_state_record(0);
        {
          Timeline *timeline = base->timeline;
          s32 flags = s->flags;
          u8 *record = s->record;
          const void **entries = timeline->entries;
          u32 index = (((u32) flags) * 3) + 0x3C;
          build_render_record_from_timeline(entries[index], record, s->time);
        }
        pop_render_state_record();
      }
      if (!(s->flags & 1))
      {
        pop_render_state_record();
      }
    }
    base = (Scene *) D_0046FDFC;
    resource = base->resource;
    D_00470704 = resource;
    D_0047070C = 0x04010000;
    D_00470708 = 0;
    set_resource_translation_context(resource, 0x04010000);
    D_00470238 = 0;
    push_render_state_record(0);
    load_default_render_state_record(0);
    FUN_00238790(s->data, s->flags, s->index, 0, s->time);
    if (s->flags & 1)
    {
      pop_render_state_record();
    }
    if (s->record)
    {
      *((s32 *) (s->record + 4)) ^= 1;
      push_render_state_record(0);
      {
        Timeline *timeline = base->timeline;
        s32 flags = s->flags;
        u8 *record = s->record;
        const void **entries = timeline->entries;
        u32 index = (((u32) flags) * 3) + 0x3A;
        build_render_record_from_timeline(entries[index], record, s->time);
      }
      pop_render_state_record();
    }
    if (!(s->flags & 1))
    {
      pop_render_state_record();
    }
  }
}

