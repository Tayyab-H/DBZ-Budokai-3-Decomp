#include "m2c_prelude.h"
M2C_UNK FUN_002535b0();
M2C_UNK FUN_00253690();
u8 *FUN_00259cc0();
M2C_UNK load_default_render_state_record();
M2C_UNK pop_render_state_record();
M2C_UNK push_render_state_record();
M2C_UNK retire_tcb_record();
void set_render_record_value(void *, s32, f32);
M2C_UNK set_resource_translation_context();
M2C_UNK update_render_animation_node();
extern u8 *D_0046FDFC;
extern s32 D_00470238, D_00470704, D_00470708, D_0047070C;
extern f32 D_00470710;
extern s32 D_0047072C;
extern s32 D_0058BEB0[];
extern u8 *D_0058BF1C[];
typedef struct State {
 f32 time;
 s32 unk4, active, slot;
 u8 *render;
 s32 unk14, unk18, unk1c, resource, entry, transform;
} State;
typedef struct Lookup { u8 *ptr; s32 unk4; s16 index; } Lookup;
void FUN_00237bb0(State *self)
{
  Lookup result;
  f32 *value;
  f32 *other;
  f32 t;
  f32 old;
  f32 limit;
  f32 height;
  s32 *slot;
  u8 *data;
  u8 *base;
  s32 start;
  base = D_0046FDFC;
  t = self->time + D_00470710;
  self->time = t;
  if (!(t < 85.0f))
  {
    s32 index = self->slot;
    if (D_0047072C)
    {
      slot = &D_0058BEB0[index];
      if (*slot)
      {
        retire_tcb_record(*slot);
        *slot = 0;
      }
    }
    return;
  }
  if ((self->active == 1) && D_0058BF1C[0])
  {
    other = (f32 *) (D_0058BF1C[0] + 0x30);
    if (!(t < 8.0f))
    {
      if ((*other) < 8.0f)
      {
        self->time = 8.0f;
      }
      else
      {
        self->time = 8.0f;
        *other = 8.0f;
        self->active = 0;
      }
    }
    else
    {
      if (!((*other) < 8.0f))
      {
        *other = 8.0f;
      }
    }
  }
  if (self->render)
  {
    s32 context = *((s32 *) (base + 0xE84));
    D_00470704 = context;
    D_0047070C = 0x04010000;
    D_00470708 = 0;
    set_resource_translation_context(context, 0x04010000);
    D_00470238 = 0;
    push_render_state_record(0);
    load_default_render_state_record(0);
    set_render_record_value(self->render, 1, self->time);
    update_render_animation_node(self->render);
    pop_render_state_record();
    FUN_002535b0(self->transform, (*((u8 **) (self->render + 0x30))) + 0x40);
    data = *((u8 **) (self->render + 0x30));
    old = *((f32 *) (data + 0x40));
    *((f32 *) (data + 0x40)) = *((f32 *) (data + 0x48));
    *((f32 *) ((*((u8 **) (self->render + 0x30))) + 0x48)) = old;
  }
  FUN_00253690(*((s32 *) (&((s32 *) (base + 0xEC0))[self->resource])), self->entry, &result);
  base = (s32 *) (result.ptr + 0x18);
  slot = base;
  data = (u8 *) (*((s32 *) (result.ptr + 0x14)) + (s32) result.ptr);
  start = *slot;
  height = (f32) (*((s16 *) ((result.ptr + (*((s32 *) (data + ((result.index - start) * 4))))) + 0x10)));
  data = *((u8 **) (FUN_00259cc0(self->render, 0x8D, data, result.ptr) + 0x30));
  value = (f32 *) (data + 0x30);
  limit = -height;
  if ((*value) < limit)
  {
    *value = limit;
  }
  value = (f32 *) FUN_00259cc0(self->render, 0x8E);
  limit = 564.0f - height;
  value = (*((f32 **) (((u8 *) value) + 0x30))) + 8;
  if ((*value) < limit)
  {
    *value = limit;
  }
}


