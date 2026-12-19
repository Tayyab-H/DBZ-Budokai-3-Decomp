#include "m2c_prelude.h"
extern s32 D_0051CD0C[];
extern M2C_UNK D_00469798[];
extern void FUN_001f16b0();
extern void FUN_001f1770();
s32 get_resource_header_entry();
s32 create_ordered_resource_record_with_children();
u8 *register_priority_ordered_record();
void memset_001258f8();
void apply_render_parameter_pair_if_second_nonzero(u8 *, void *, float, float);
void select_character_transform_matrix_with_vu_save();
void evaluate_character_quaternion_hierarchy();
typedef struct Cache { s32 key; s32 pad4; float value; float reset; u8 *items; } Cache;
typedef struct Model { u8 pad[0x418]; s32 count; Cache cache; } Model;
typedef struct State {
 Model *model; float value; s32 index; s32 padC; s32 key; s32 pad14; s32 active; float parameter;
} State;
typedef struct Owner { s32 x; u8 *other; State *state; } Owner;
void FUN_001f3fe0(Owner *arg0, s32 arg1, s32 arg2, float fparg0)
{
  s32 resource;
  s32 entry;
  s32 child;
  s32 key;
  s32 found;
  u8 *record;
  u8 *data;
  State *state;
  Model *model;
  s32 i;
  s32 offset;
  Cache *cache;
  resource = *D_0051CD0C;
  entry = get_resource_header_entry(resource, 0x280);
  found = get_resource_header_entry(resource, arg2);
  if (found)
  {
    child = create_ordered_resource_record_with_children(found, 0x02000000, 0);
    record = register_priority_ordered_record(0x85000000, D_00469798, arg0, FUN_001f16b0, FUN_001f1770);
    *((s32 *) (record + 0x20)) &= ~0x800;
    *((s32 *) (record + 0x20)) |= 0x800;
    memset_001258f8(record + 0x30, 0, 0x80);
    *((s32 *) (record + 0x34)) = entry;
    *((s32 *) (record + 0x38)) = child;
    *((s32 *) (record + 0x3C)) = arg1;
    *((float *) (record + 0x80)) = fparg0;
    state = arg0->state;
    data = record + 0x30;
    if (state)
    {
      if (state)
      {
        state->active = 1;
        i = state->index;
        model = state->model;
        offset = i + 1;
        key = (offset << 16) | state->key;
        cache = &model->cache;
        if (cache->key != key)
        {
          if (0 < ((s64) model->count))
          {
            i = 0;
            offset = 0;
            do
            {
              i++;
              *((s32 *) ((cache->items + offset) + 0x30)) = -1;
              *((s32 *) ((cache->items + offset) + 0x34)) = -1;
              *((s32 *) ((cache->items + offset) + 0x38)) = -1;
              offset += 0x40;
            }
            while (i < model->count);
          }
          cache->reset = -1.0f;
        }
        cache->key = key;
        state->model->cache.value = state->value;
        apply_render_parameter_pair_if_second_nonzero((u8 *) state->model, state, 0.0f, state->parameter);
      }
      select_character_transform_matrix_with_vu_save(arg0->state->model, arg1, data + 0x10);
    }
    else
    {
      evaluate_character_quaternion_hierarchy((*((s32 *) ((*(*((u8 ***) ((*((u8 **) arg0->other)) + 0x1C)))) + 0x14))) + (arg1 * 0x50), data + 0x10);
    }
  }
}

