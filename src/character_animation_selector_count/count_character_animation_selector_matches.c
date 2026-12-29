#include "m2c_prelude.h"
typedef struct {u8 pad00[0x15];u8 selector;u8 pad16[0x12];} Metadata;
extern Metadata D_004E0660[];
extern u8 *D_00470570;
s32 count_character_animation_selector_matches(void *character_or_null, s32 selector)
{
  u8 *record;
  int count;
  s32 i;
  int matches;
  u8 *scene;
  Metadata *entry_copy;
    s8 *cursor;
    s8 *slot_s8;
    s8 *table;
    u8 *slot;
  scene = D_00470570;
  if (character_or_null == 0)
  {
    count = *((s32 *) (scene + 0x88D8));
    record = scene + 0x830;
  }
  else
  {
    record = (u8 *) character_or_null;
    count = 1;
  }
  matches = 0;
  if (selector < 100)
  {
    for (i = 0; i < count; i++, record += 0x2020)
    {
      cursor = record;
      table = cursor + 0x1FBD;
      slot = table + selector;
      slot_s8 = (s8 *) slot;
      cursor = slot_s8;
      matches += *cursor;
    }

  }
  else
  {
    for (i = 0; i < count; i++, record += 0x2020)
    {
      s16 index = *((s16 *) (record + 0x1FF0));
      Metadata *entry;
      u8 value;
      if (index == 0)
      {
        entry = 0;
      }
      else
      {
        entry = &D_004E0660[index];
      }
      entry_copy = entry;
      if (entry_copy)
      {
        value = entry->selector;
      }
      else
      {
        value = 0;
      }
      if (selector == value)
      {
        matches++;
      }
    }

  }
  return matches;
}


