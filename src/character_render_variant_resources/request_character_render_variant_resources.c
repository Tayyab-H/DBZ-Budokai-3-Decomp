#include "m2c_prelude.h"
typedef struct ResourceSlot { s32 state; s32 a,b,c,d; s32 request; s32 busy; } ResourceSlot;
u8 *create_character_resource_context(s32,s32,s32,s32,s32);
s32 queue_file_read_by_id(s32,s32,s32);
s32 request_character_render_variant_resources(u8 *p, u8 *variant)
{
  u8 *table = *((u8 **) (p + 0x1cf8));
  ResourceSlot *first = (ResourceSlot *) (p + 0x1ed8);
  s32 *file = (s32 *) (table + 0x28);
  s32 *second = (s32 *) (p + 0x1ef0);
  ResourceSlot *slot;
  u8 *entry;
  u8 *result;
  s32 id;
  s32 index;
  s32 offset;
 s32 index2; s32 offset2;
  s32 request;
  u8 **context;
  id = *((s32 *) (table + 0x20));
  if (id != (-1))
  {
    request = queue_file_read_by_id(id, 0, 1);
    first->request = request;
    *((s32 *) (p + 0x1ef8)) = request;
  }
  id = *file;
  if (id != (-1))
  {
    request = queue_file_read_by_id(id | 0x10000, 0, 1);
    second[1] = request;
    *((s32 *) (p + 0x1ef8)) = request;
  }
  slot = (ResourceSlot *) (p + 0x1df8);
  if (((!slot->busy) && (!slot->state)) && (!slot->request))
  {
    id = *(*((s32 **) (p + 0x1cf8)));
    if (id != (-1))
    {
      request = queue_file_read_by_id(id, 0, 1);
      slot->request = request;
      *((s32 *) (p + 0x1ef8)) = request;
    }
  }
  index = *((s16 *) (variant + 0x16));
  offset = index * 4;
  context = &((u8 **)(p + 0x1db8))[index];
  if (!(*context))
  {
    entry = (*((u8 **) (p + 0x1cf8))) + (index * 20);
    result = create_character_resource_context(*((s16 *) (entry + 0xd6)), *((s16 *) (entry + 0xd8)), ((s8 *)(p + 0x1d0c))[index], *((s32 *) (p + 0x1350)), 0);
    if (result)
    {
      *((s32 *) (p + 0x1ef8)) = *((s32 *) (result + 0x20));
      *context = result;
    }
  }
  slot = (ResourceSlot *) ((p + (index * 28)) + 0x1df8);
  if (((!slot->busy) && (!slot->state)) && (!slot->request))
  {
    id = *((s32 *) ((*((u8 **) (p + 0x1cf8))) + offset));
    if (id != (-1))
    {
      request = queue_file_read_by_id(id, 0, 1);
      slot->request = request;
      *((s32 *) (p + 0x1ef8)) = request;
    }
  }
  index2 = *((s16 *) (variant + 0x14));
 index = index2;
  offset = index * 4;
  context = &((u8 **)(p + 0x1db8))[index];
  if (!(*context))
  {
    entry = (*((u8 **) (p + 0x1cf8))) + (index * 20);
    result = create_character_resource_context(*((s16 *) (entry + 0xd6)), *((s16 *) (entry + 0xd8)), ((s8 *)(p + 0x1d0c))[index], *((s32 *) (p + 0x1350)), 0);
    if (result)
    {
      *((s32 *) (p + 0x1ef8)) = *((s32 *) (result + 0x20));
      *context = result;
    }
  }
  slot = (ResourceSlot *) ((p + (index * 28)) + 0x1df8);
  if (((!slot->busy) && (!slot->state)) && (!slot->request))
  {
    id = *((s32 *) ((*((u8 **) (p + 0x1cf8))) + offset));
    if (id != (-1))
    {
      request = queue_file_read_by_id(id, 0, 1);
      slot->request = request;
      *((s32 *) (p + 0x1ef8)) = request;
    }
  }
  if ((*((s32 *) (p + 0x1cfc))) == 42)
  {
    if (!(*((u8 **) (p + 0x1dbc))))
    {
      entry = *((u8 **) (p + 0x1cf8));
      result = create_character_resource_context(*((s16 *) (entry + 0xea)), *((s16 *) (entry + 0xec)), *((s8 *) (p + 0x1d0d)), *((s32 *) (p + 0x1350)), 0);
      if (result)
      {
        *((s32 *) (p + 0x1ef8)) = *((s32 *) (result + 0x20));
        *((u8 **) (p + 0x1dbc)) = result;
      }
    }
    slot = (ResourceSlot *) (p + 0x1e14);
    if (((!slot->busy) && (!slot->state)) && (!slot->request))
    {
      id = *((s32 *) ((*((u8 **) (p + 0x1cf8))) + 4));
      if (id != (-1))
      {
        request = queue_file_read_by_id(id, 0, 1);
        slot->request = request;
        *((s32 *) (p + 0x1ef8)) = request;
      }
    }
  }
  return *((s32 *) (p + 0x1ef8));
}

