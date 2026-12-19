#include <stdint.h>

typedef struct { uint16_t values[9]; } MaskList;
typedef struct { char pad[14]; uint16_t a; char pad2[94]; uint16_t b; char pad3[72]; } CharacterMasks;
extern CharacterMasks D_00492FC0[];

int32_t count_matching_character_mask_entries(int32_t key)
{
  int32_t count = 0;
  MaskList list = {{0x10, 0x20, 0x40, 0x80, 0x1000, 0x2000, 0x4000, 0x8000, 0}};
  uint16_t *entry = list.values;
  if (*entry)
  {
    CharacterMasks *character = &D_00492FC0[key];
    unsigned int masks = character->a | character->b;
    do
    {
      if ((*entry) & masks)
      {
        count++;
      }
      entry++;
    }
    while (*entry);
  }
  return count;
}

