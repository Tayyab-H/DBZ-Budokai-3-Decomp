#include "m2c_prelude.h"
typedef struct { s16 id; s16 offset; } Entry;
typedef struct { s64 mask; u8 pad[5]; u8 limit; u8 rest[26]; } Info;
extern Entry D_004530D0[];
extern void *D_00470808;
extern Info D_004E0660[];
extern u8 D_0058F710[];
unsigned int FUN_00273210(void)
{
  u8 *data = *((u8 **) (((u8 *) D_00470808) + 0x54));
  Info *infos = D_004E0660;
  s32 result = -1;
  s32 best = -1;
  s32 min = 10;
  unsigned short new_var;
  s32 i = 0;
  Entry *entry = D_004530D0;
  s64 mask = *((s64 *) (D_0058F710 + ((*((s32 *) (((u8 *) D_00470808) + 0x50))) * 0xD680)));
  do
  {
    s16 id;
    Info *info;
    s32 value;
    if (!data[entry->offset])
    {
      break;
    }
    id = entry->id;
    info = &infos[id];
    if (info->mask && (!(mask & info->mask)))
    {
      break;
    }
    value = data[id];
    if (!value)
    {
      result = D_004530D0[i].id;
      break;
    }
    if ((value < info->limit) && (value < min))
    {
      best = (s16) id;
      min = value;
    }
    i++;
    entry++;
  }
  while (i < 79);
  if (result > 0)
  {
    return result;
  }
  if (best > 0)
  {
    return best;
  }
  else
  {
    best = -1;
  }
  return best;
}


