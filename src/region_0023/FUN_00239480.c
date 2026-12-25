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
typedef struct State {
 f32 time;
 s32 flags;
 s32 index;
 GalleryGlyph *data[3];
 u8 *record;
 u8 *child;
} State;
void FUN_00239480(u8 *arg0)
{
  State *s;
  u8 *result;
  u8 *base;
  u8 *child;
  s32 n;
  u8 *resource;
  void *callback;
  if ((*((s32 *) (D_00470570 + 0x88EC))) == 0)
  {
    s = (State *) (arg0 + 0x30);
    result = (u8 *)FUN_0021c400(FUN_0021c3d0(*((s32 *) (arg0 + 0x34))));
    s->time += D_00470710;
    if ((((*((s32 *) result)) & 1) && ((n = *((s32 *) (result + 0x14))) > 1)) && (n != s->index))
    {
      if (FUN_00239720 == 0) callback=0;
      else callback=(void *)FUN_00239720;
      *((void **)(arg0+0x1C)) = callback;
      child=s->child;
      if (FUN_00239200==0) callback=0;
      else callback=(void *)FUN_00239200;
      *((void **)(child+0x1C)) = callback;
      s->time=0.0f;
      base=D_0046FDFC;
      resource = *((u8 **) (base + 0xE84));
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
        build_render_record_from_timeline(*((void **) ((*((u8 **) ((*((u8 **) (base + 0xE88))) + 0x1C))) + (((s->flags * 3) + 0x3B) * 4))), s->record, s->time);
        pop_render_state_record();
      }
      if (!(s->flags & 1))
      {
        pop_render_state_record();
      }
      return;
    }
    base = D_0046FDFC;
    resource = *((u8 **) (base + 0xE84));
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
      build_render_record_from_timeline(*((void **) ((*((u8 **) ((*((u8 **) (base + 0xE88))) + 0x1C))) + (((s->flags * 3) + 0x3C) * 4))), s->record, s->time);
      pop_render_state_record();
    }
    if (!(s->flags & 1))
    {
      pop_render_state_record();
    }
    if (!(s->time < 7.0f))
    {
      retire_tcb_record(arg0);
    }
  }
}



