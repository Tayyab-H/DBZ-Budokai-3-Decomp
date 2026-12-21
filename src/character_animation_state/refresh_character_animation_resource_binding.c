#include "m2c_prelude.h"
typedef struct Entry { s32 name; s32 value; } Entry;
typedef struct Motion { Entry *entries; s8 *factory; } Motion;
typedef struct Binding {
 u8 pad[0x14]; s16 index14; s16 index16; u8 pad18[0xE]; s16 index26;
 u8 pad28[0x20]; s8 *table; Motion *motion; u8 pad50[8]; s32 auxiliary;
} Binding;
typedef struct Pair { Binding *binding; s32 value; } Pair;
typedef struct Character {
 u8 pad[0x52C]; Pair *pair; Binding *binding; s32 auxiliary;
 Motion *motion; Binding *indices; s32 value; s8 *slot;
 u8 pad548[4]; s32 kind; u8 pad550[4]; s32 index; u8 pad558[0x10]; s8 *resources;
 u8 pad56C[0x100]; s8 flag; u8 pad66D[3]; s8 id0,id1,id2,id3,id4;
} Character;
void update_character_animation_state_mask(Character *, s32);
void copy_motion_matrices_by_name(Motion *, Motion *);
void install_character_transform_resource_context(Motion *);
s32 find_motion_factory_entry(s8 *, void *);
void mark_character_auxiliary_resources_active(s32);
extern s8 D_00469650[],D_00469660[],D_00469668[],D_00469670[],D_00469678[],D_00469680[];
s32 refresh_character_animation_resource_binding(Character *c)
{
  s8 *new_var3;
  s32 new_var2;
  s32 index;
  s8 *resources;
  Pair *pair;
  Binding *binding;
  s32 value;
  Motion *oldmotion;
  Motion *motion;
  Binding *indices;
  s32 a;
  s32 b;
  s8 *new_var;
  s32 changed = 0;
  s32 d;
  s32 i;
  s8 *table;
  s8 *entry;
  s32 first;
  resources = c->resources;
  pair = c->pair;
  index = c->index;
  if (index >= 0)
  {
    Pair *next = ((Pair **) (resources + 0x1DB8))[index];
    if (pair != next)
    {
      c->pair = next;
      pair = next;
      update_character_animation_state_mask(c, -1);
    }
  }
  if (pair)
  {
    binding = pair->binding;
    oldmotion = c->motion;
    motion = binding->motion;
    value = pair->value;
    if (motion != oldmotion)
    {
      if (motion && oldmotion)
      {
        copy_motion_matrices_by_name(motion, oldmotion);
        install_character_transform_resource_context(binding->motion);
      }
      oldmotion = c->motion;
      if (oldmotion)
      {
        indices = c->indices;
        index = indices->index26;
        a = (index >= 0) ? (oldmotion->entries + index)[1].name : 0;
        index = indices->index14;
        b = (index >= 0) ? (oldmotion->entries + index)[1].name : 0;
        index = indices->index16;
        d = (index >= 0) ? (oldmotion->entries + index)[1].name : 0;
      }
      else
      {
        a = 0;
        b = 0;
        d = 0;
      }
      c->binding = binding;
      c->auxiliary = binding->auxiliary;
      c->motion = binding->motion;
      c->indices = binding;
      c->slot = (resources + (c->index * 4)) + 0x1DD8;
      table = c->binding->table;
      i = 0;
      new_var = table;
      if (0 < (*((s32 *) (new_var + 4))))
      {
        entry = new_var;
        do
        {
          *((s32 *) (entry + 8)) = 0;
          i++;
          entry += 8;
        }
        while (i < (*((s32 *) (new_var + 4))));
      }
      index = c->indices->index26;
      if (index >= 0)
      {
        c->motion->entries[index + 1].name = a;
      }
      index = c->indices->index14;
      if (index >= ((0 - 1) + 1))
      {
        c->motion->entries[index + 1].name = b;
      }
      index = c->indices->index16;
      if (index >= ((0 - 1) + 1))
      {
        c->motion->entries[index + 1].name = d;
      }
      motion = c->motion;
      c->id0 = 0;
      c->id1 = 0;
      c->id3 = 0;
      c->id4 = 0;
      c->id2 = 0;
      switch (c->kind)
      {
        case 1:
          find_motion_factory_entry(motion->factory, D_00469650);
          c->id1 = find_motion_factory_entry(motion->factory, D_00469660);
          break;

        case 8:
          first = find_motion_factory_entry(motion->factory, D_00469650);
          c->id1 = find_motion_factory_entry(motion->factory, D_00469660);
          motion->entries[c->id1 + 1].name = 0;
          motion->entries[first + 1].name = 0;
          break;

        case 28:
          c->id0 = find_motion_factory_entry(motion->factory, D_00469668);
          break;

        case 14:
          c->id2 = find_motion_factory_entry(motion->factory, D_00469670);
          c->id3 = find_motion_factory_entry(motion->factory, D_00469678);
          c->id4 = find_motion_factory_entry(motion->factory, D_00469680);
          motion->entries[c->id3 + 1].name = -1;
          motion->entries[c->id4 + 1].name = -1;
          break;

      }

      mark_character_auxiliary_resources_active(c->auxiliary);
      changed = 1;
    }
    c->value = value;
    c->flag = 0;
  }
  else
  {
    c->binding = 0;
    c->motion = 0;
    c->indices = 0;
    c->value = 0;
  }
  return changed;
}
