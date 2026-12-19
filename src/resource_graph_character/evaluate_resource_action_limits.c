#include "m2c_prelude.h"
typedef struct Entry { u16 kind; s16 count; u8 *items; } Entry;
typedef struct Resource { u8 pad[0x28]; s32 count; Entry *entries; } Resource;
typedef struct Context { u8 pad[0xB74]; Resource *resource; u8 pad2[0xE0]; f32 limit; u8 pad3[0x50]; s16 state; u8 pad4[0xAF2]; u8 *other; } Context;
f32 measure_maximum_context_planar_distance();
s32 evaluate_resource_action_limits(Context *ctx, s32 *out)
{
  f32 distance;
  s32 temp_v1;
  s32 result;
  Entry * entry;
  u8 * other;
  u16 kind;
  Resource * resource;
  u8 * item;
  Entry * new_var;
  s32 maximum;
  u32 value;
  s32 i;
  s32 j;
  if (out)
  {
    *out = 0;
  }
  result = 0;
  if (ctx->state == 15)
  {
    distance = measure_maximum_context_planar_distance(0);
    temp_v1 = (s32) ctx->other;
    other = 0;
    if (temp_v1)
    {
      other = (u8 *) (temp_v1 + 0x20);
    }
    resource = ctx->resource;
    maximum = 0;
    if (resource)
    {
      entry = resource->entries;
      for (i = 0; i < ctx->resource->count; i++, entry++)
      {
        new_var = entry;
        kind = entry->kind;
        if ((kind == 1) || (kind == 7))
        {
          item = entry->items;
          for (j = 0; j < entry->count; j++, item += 16)
          {
            value = *((u16 *) item);
            if ((*((s8 *) (item + 3))) == 0)
            {
              value--;
            }
            if (maximum < ((s32) value))
            {
              maximum = (s32) value;
            }
            if (((new_var->kind == 1) && ((*((u16 *) (item + 8))) & 2)) && out)
            {
              *out = 1;
            }
          }

        }
      }

      if (maximum && (((f32) maximum) <= ctx->limit))
      {
        result = 1;
      }
    }
    if ((other && (!(distance <= ((f32) (*((s16 *) (other + 10))))))) && out)
    {
      *out = 0;
    }
  }
  return result;
}



