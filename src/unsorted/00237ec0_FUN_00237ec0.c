#include "m2c_prelude.h"
M2C_UNK FUN_002535b0();
M2C_UNK FUN_00253690();
u8 *FUN_00259cc0();
M2C_UNK load_default_render_state_record();
M2C_UNK pop_render_state_record();
M2C_UNK push_render_state_record();
M2C_UNK retire_tcb_record();
void set_render_record_value(u8 *, s32, f32);
M2C_UNK set_resource_translation_context();
M2C_UNK update_render_animation_node();
extern u8 *D_0046FDFC;
extern s32 D_00470238, D_00470704, D_00470708, D_0047070C;
extern f32 D_00470710;
extern s32 D_0047072C;
extern s32 D_0058BEB0[];
extern u8 *D_0058BF24[];
typedef struct Result { u8 *ptr; s32 pad; s16 index; s16 pad2; } Result;
void FUN_00237ec0(u8 *arg0)
{
  Result result;
  u8 *new_var;
  f32 f;
  f32 limit;
  f32 other;
  f32 *value;
  u8 *base;
  u8 *p;
  u8 *q;
  u8 *data;
  s32 *slot;
  s32 index;
  s32 context;
  u8 *new_var2;
  s32 first;
  f32 *value2;
  base = D_0046FDFC;
  f = (*((f32 *) arg0)) + D_00470710;
  *((f32 *) arg0) = f;
  if (!(f < 85.0f))
  {
    index = *((s32 *) (arg0 + 0xC));
    if (D_0047072C != 0)
    {
      slot = (s32 *) (((u8 *) D_0058BEB0) + (index * 4));
      if ((*slot) != 0)
      {
        retire_tcb_record(*slot);
        *slot = 0;
      }
    }
    return;
  }
  if (((*((s32 *) (arg0 + 8))) == 1) && (D_0058BF24[0] != 0))
  {
    p = D_0058BF24[0] + 0x30;
    if (!(f < 8.0f))
    {
      if ((*((f32 *) p)) < 8.0f)
      {
        *((f32 *) arg0) = 8.0f;
      }
      else
      {
        *((f32 *) arg0) = 8.0f;
        *((f32 *) p) = 8.0f;
        *((s32 *) (arg0 + 8)) = 0;
      }
    }
    else
    {
      if (!((*((f32 *) p)) < 8.0f))
      {
        *((f32 *) p) = 8.0f;
      }
    }
  }
  if ((*((u8 **) (arg0 + 0x10))) != 0)
  {
    context = *((s32 *) (base + 0xE84));
    D_00470704 = context;
    D_0047070C = 0x04010000;
    D_00470708 = 0;
    set_resource_translation_context(context, 0x04010000);
    D_00470238 = 0;
    push_render_state_record(0);
    load_default_render_state_record(0);
    set_render_record_value(*((u8 **) (arg0 + 0x10)), 1, *((f32 *) arg0));
    update_render_animation_node(*((u8 **) (arg0 + 0x10)));
    pop_render_state_record();
    FUN_002535b0(*((s32 *) (arg0 + 0x28)), (*((s32 *) ((*((u8 **) (arg0 + 0x10))) + 0x30))) + 0x40);
  }
  FUN_00253690(((s32 *) (base + 0xEC0))[*((s32 *) (arg0 + 0x20))], *((s32 *) (arg0 + 0x24)), &result);
  data = result.ptr;
  first = *((s32 *) (data + 0x18));
  index = *((s32 *) (data + 0x14));
  p = (u8 *)((u32)index + (u32)data);
  index = result.index;
  limit = (f32) (*((s16 *) ((data + (*((s32 *) (p + ((index - first) * 4))))) + 0x10)));
  new_var2 = *((u8 **) (FUN_00259cc0(*((u8 **) (arg0 + 0x10)), 0x84) + 0x30));
  new_var = new_var2;
  q = new_var;
  value = (f32 *) (q + 0x38);
  if (!((*value) <= limit))
  {
    *value = limit;
  }
  p = FUN_00259cc0(*((u8 **) (arg0 + 0x10)), 0x85);
  other = 36.0f + limit;
  q = *((u8 **) (p + 0x30));
  value2 = (f32 *) (q + 0x20);
  if (!((*value2) <= other))
  {
    *value2 = other;
  }
}



