#include "m2c_prelude.h"

void FUN_002f8de0(void *arg0)
{
  u8 *base;
  s32 index;
  s8 *entry;
  s16 *source;
  s16 *dest;
  s16 *count;
  s32 i;
  s16 value;
  base = *((u8 **) (((u8 *) arg0) + 0x30));
  index = *((s8 *) ((*((u8 **) (((u8 *) arg0) + 0x34))) + 2));
  base[0xB60] = index;
  base[0xB61] = base[index + 0x420];
  dest = &(((s8 *) base) + (index * 12))[0x259];
  ;
  *((s8 *) (base + 0xB64)) = (((s8 *) base) + (index * 12))[0x258];
  *((s8 *) (base + 0xB65)) = *(s8 *)dest;
  *((s8 *) (base + 0xB66)) = (((s8 *) base) + (index * 12))[0x25A];
  *((s8 *) (base + 0xB67)) = (((s8 *) base) + (index * 12))[0x25B];
  *((s8 *) (base + 0xB68)) = (((s8 *) base) + (index * 12))[0x25C];
  *((s8 *) (base + 0xB69)) = (((s8 *) base) + (index * 12))[0x25D];
  *((s8 *) (base + 0xB6A)) = (((s8 *) base) + (index * 12))[0x25E];
  *((s8 *) (base + 0xB6B)) = (((s8 *) base) + (index * 12))[0x25F];
  *((s32 *) (base + 0xB6C)) = *((s32 *) ((((s8 *) base) + (index * 12)) + 0x260));
  count = (s16 *) (base + 0xB70);
  dest = count;
  source = (s16 *) (base + (index * 14));
  *count = 0;
  i = 0;
  do
  {
    value = source[0x22];
    dest[1] = value;
    if (value != 0)
    {
      *count = (*count) + 1;
    }
    i++;
    source++;
    dest++;
  }
  while (i < 7);
}

