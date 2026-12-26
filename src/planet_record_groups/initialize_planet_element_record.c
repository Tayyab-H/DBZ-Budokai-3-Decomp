#include "m2c_prelude.h"
void *allocate_pool_block(u32, s32, const char *, u32);
void *create_motion_object(void *, s32, void *);
void *initialize_resource_descriptor(void *, void *);
void initialize_resource_mapping_storage(void *, void *);
void memset_001258f8(void *, s32, s32);
void populate_object_resource_match_indices(void *, s32, void *);
void populate_resource_mapping_matches(void *, s32, void *);
extern char D_004698D8[];
typedef struct { u32 key; s32 pad[3]; u8 *items; } Mapping;
typedef struct { s32 id; f32 scale, speed; } Params;
typedef struct { s32 count; void *resource; Params *params; s32 pad; } Entry;
typedef struct { s32 count0,count1; void *resource; Entry *entries0,*entries1; } Input;
typedef struct { u8 *object; f32 time; s32 index,id,flags; f32 scale; s32 active; f32 speed; } Record;
typedef struct { Input *input; void *resource; Record *record,*other; u8 *last; } Output;
#define W(p,o) (*(s32 *)((s8 *)(p)+(o)))
#define P(p,o) (*(u8 **)((s8 *)(p)+(o)))
#define F(p,o) (*(f32 *)((s8 *)(p)+(o)))
void initialize_planet_element_record(Input *arg0, Output *arg1)
{
  s32 i;
  s32 value;
  Record *record;
  Record *other;
  u8 *ptr;
  s32 off;
  u8 *object;
  u32 mapping_key;
  Mapping *mapping;
  Entry *entry;
  s32 j;
  arg1->input = arg0;
  arg1->resource = initialize_resource_descriptor(arg0->resource, 0);
  off = 0;
  if (arg0->count0 > 0)
  {
    arg1->record = (Record *) allocate_pool_block(0x20, 0, D_004698D8, 0x685);
    memset_001258f8(arg1->record, 0, 0x20);
    record = arg1->record;
    record->object = create_motion_object(arg1->resource, 0, 0);
    i = 0;
    if (0 < arg0->count0)
    {
      off = 0;
      do
      {
        populate_object_resource_match_indices(record->object, i, ((Entry *) (((u8 *) arg0->entries0) + off))->resource);
        i++;
        off += 0x10;
      }
      while (i < arg0->count0);
    }
    record->active = 1;
    ptr = *((u8 **) (((s8 *) record->object) + 0x46C));
    if (ptr)
    {
      value = *((s32 *) (((s8 *) ptr) + 0x10));
    }
    else
    {
      value = -1;
    }
    record->id = value;
    entry = arg0->entries0;
    if (entry->count > 0)
    {
      record->speed = entry->params->speed;
      record->scale = arg0->entries0->params->scale;
      record->flags = arg0->entries0->params->id;
    }
    else
    {
      record->speed = 1.0f;
      record->scale = 1.0f;
    }
    mapping_key = (((u32)record->index + 1u) << 16) | (u32)record->flags;
    object = record->object;
    mapping = (Mapping *) (object + 0x41C);
    if (mapping->key != mapping_key)
    {
      j = 0;
      if (0 < (*((s32 *) (object + 0x418))))
      {
        s32 offset;
        offset = 0;
        do
        {
          j++;
          *((s32 *) ((mapping->items + offset) + 0x30)) = -1;
          *((s32 *) ((mapping->items + offset) + 0x34)) = -1;
          *((s32 *) ((mapping->items + offset) + 0x38)) = -1;
          offset += 0x40;
        }
        while (j < (*((s32 *) (object + 0x418))));
      }
      *((f32 *) (((s8 *) mapping) + 0xC)) = -1.0f;
    }
    mapping->key = mapping_key;
    *((f32 *) (((s8 *) record->object) + 0x424)) = record->time;
  }
  if (arg0->count1 > 0)
  {
    arg1->other = (Record *) allocate_pool_block(0x20, 0, D_004698D8, 0x6A9);
    memset_001258f8(arg1->other, 0, 0x20);
    other = arg1->other;
    other->object = allocate_pool_block(0x2044, 0, D_004698D8, 0x6AE);
    initialize_resource_mapping_storage(other->object, arg1->resource);
    i = 0;
    if (0 < arg0->count1)
    {
      off = 0;
      do
      {
        populate_resource_mapping_matches(other->object, i, ((Entry *) (((u8 *) arg0->entries1) + off))->resource);
        i++;
        off += 0x10;
      }
      while (i < arg0->count1);
    }
    other->active = 1;
    ptr = *((u8 **) (((s8 *) other->object) + 4));
    if (ptr)
    {
      value = *((s32 *) (((s8 *) ptr) + 0x10));
    }
    else
    {
      value = 0;
    }
    other->id = value;
    entry = arg0->entries1;
    if (entry->count > 0)
    {
      other->scale = entry->params->scale;
    }
    else
    {
      other->scale = 1.0f;
    }
  }
  arg1->last = allocate_pool_block(0x10, 0, D_004698D8, 0x6C3);
  memset_001258f8(arg1->last, 0, 0x10);
  *((f32 *) (((s8 *) arg1->last) + 8)) = 1.0f;
}




