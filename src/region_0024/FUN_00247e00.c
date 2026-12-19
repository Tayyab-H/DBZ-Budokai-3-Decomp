#include "m2c_prelude.h"
typedef struct Entry { u8 pad[0x30]; s32 x,y,z; u8 tail[4]; } Entry;
typedef struct State { s32 id; s32 pad; f32 time; f32 reset; Entry *entries; } State;
typedef struct Model { u8 pad[0x418]; s32 count; State state; } Model;
typedef struct Sub { u8 pad[8]; Model *model; s32 padC; f32 time; s32 id; s32 pad18[2]; s32 stamp; void (*callback)(); } Sub;
typedef struct Obj { u8 pad[0x30]; Sub sub; } Obj;
extern s32 D_00470734;
extern f32 D_0051CD24[];
extern void apply_render_parameter_pair_if_second_nonzero(Model *, float, float);
void FUN_00247e00(Obj *arg0)
{
  Sub *sub;
  Model *model;
  s32 id;
  State *state;
  float dt;
  Model *new_var;
  s32 i;
  s32 offset;
  s32 packed;
  s32 high;
  u8 *lookup;
  Model *last_model;
  dt = *D_0051CD24;
  if (!(dt < 0.0f))
  {
    sub = &arg0->sub;
    if (arg0->sub.stamp != D_00470734)
    {
      sub->stamp = D_00470734;
      sub->time = 0.0f;
      if (sub->callback)
      {
        sub->callback();
      }
    }
    model = sub->model;
    id = sub->id;
    state = &model->state;
    if (state->id != id)
    {
      i = 0;
      if (i < model->count)
      {
        offset = 0;
        do
        {
          i++;
          ((Entry *) (((u8 *) state->entries) + offset))->x = -1;
          ((Entry *) (((u8 *) state->entries) + offset))->y = -1;
          ((Entry *) (((u8 *) state->entries) + offset))->z = -1;
          offset += 0x40;
        }
        while (i < model->count);
      }
      state->reset = -1.0f;
    }
    state->id = id;
    sub->model->state.time = sub->time;
    apply_render_parameter_pair_if_second_nonzero(sub->model, 0.0f, 1.0f);
    sub->time += dt;
    new_var = sub->model;
    packed = sub->id;
    last_model = new_var;
    id = ((packed >> 16) - 1) * 4;
    lookup = *((u8 **) ((u8 *) (id + (u32) last_model + 0x46C)));
    lookup = *((u8 **) (lookup + 0x14));
    if (!(sub->time < ((float) (*((s32 *) ((u8 *) (((packed & 0xFFFF) << 4) + (u32) lookup + 8)))))))
    {
      sub->time = 0.0f;
      if (sub->callback)
      {
        sub->callback(arg0);
      }
    }
  }
}

