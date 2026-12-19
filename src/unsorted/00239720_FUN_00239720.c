#include "m2c_prelude.h"
s32 FUN_0021c3d0(s32);
s32 *FUN_0021c400();
void FUN_00238790(void *, s32, s32, s32, f32);
void build_render_record_from_timeline(s32, void *, f32);
void load_default_render_state_record();
void pop_render_state_record();
void push_render_state_record();
void set_resource_translation_context();
extern u8 *D_0046FDFC;
extern s32 D_00470238;
extern u8 *D_00470570;
extern s32 D_00470704, D_00470708, D_0047070C;
extern f32 D_00470710;
extern void FUN_00239110();
extern void FUN_00239480();
typedef struct Sub {
 f32 timer;
 s32 flags;
 s32 count;
 u8 pad[12];
 u8 *record;
 u8 *owner;
} Sub;
typedef struct Obj {
 u8 pad[0x1C];
 void *func;
 u8 pad2[0x10];
 Sub sub;
} Obj;
void FUN_00239720(Obj *arg0)
{
 Sub *s;
 s32 *info;
 u8 *ctx;
 s32 count, old;
 void *f;
 u8 *o;
 if (*(s32 *)(D_00470570 + 0x88EC) == 0) {
  s = &arg0->sub;
  info = FUN_0021c400(FUN_0021c3d0(s->flags));
  load_default_render_state_record(0);
  if (info[0] & 1) {
   old = s->count;
   count = info[5];
   if (count != old && count > 1) {
    if (count >= 999) {
     if (old == 999) return;
     s->count = 999;
    } else {
     s->count = count;
     s->timer = 0.0f;
    }
   }
  }
  ctx = D_0046FDFC;
  old = *(s32 *)(ctx + 0xE84);
  D_00470704 = old;
  D_0047070C = 0x04010000;
  D_00470708 = 0;
  set_resource_translation_context(old, 0x04010000);
  D_00470238 = 0;
  push_render_state_record(0);
  load_default_render_state_record(0);
  FUN_00238790((u8 *)s + 12, s->flags, s->count, 1, s->timer);
  if (s->flags & 1) pop_render_state_record();
  if (s->record) {
   *(s32 *)(s->record + 4) ^= 1;
   push_render_state_record(0);
   build_render_record_from_timeline(*(s32 *)(*(u8 **)(*(u8 **)(ctx + 0xE88) + 0x1C) + (s->flags * 3 + 0x3B) * 4), s->record, s->timer);
   pop_render_state_record();
  }
  if (!(s->flags & 1)) pop_render_state_record();
  s->timer += D_00470710;
  if (!(info[0] & 1) && !(s->timer < 60.0f)) {
   f = (void *)FUN_00239480;
   arg0->func = f == 0 ? 0 : f;
   f = (void *)FUN_00239110;
   o = s->owner;
   *(void **)(o + 0x1C) = f == 0 ? 0 : f;
   s->timer = 0.0f;
  }
 }
}
