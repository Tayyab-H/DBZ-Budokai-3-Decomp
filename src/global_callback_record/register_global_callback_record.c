#include "m2c_prelude.h"
M2C_UNK memset_001258f8();
u8 *register_priority_ordered_record();
extern u8 D_0044AE80[], D_004698B0[], D_0051CB70[], D_0051CC20[];
extern s32 D_0051CCE0[], D_0051CD20[];
extern u8 *D_0051CD1C[];
extern void FUN_001f2570(), FUN_001f2760();

void register_global_callback_record(u8 *input)
{
  u8 *arg0;
  u8 *cursor;
  u8 *end;
  s32 region;
  u8 *record;
  s32 slot;
  u8 *header;
  s32 flags;
  s32 i;
  s8 *item;
  s32 count;
  u8 *entries;
  s32 index;
  s32 group;
  s32 *entry;
  u8 *new_var;
  u8 *data;
  arg0 = input;
  cursor = D_0051CB70;
  end = D_0051CC20;
  region = *D_0051CCE0;
  slot = *D_0051CD20;
  if (cursor != end)
  {
    do
    {
      if ((*((u8 **) (cursor + 0x10))) == arg0)
      {
        return;
      }
      cursor = *((u8 **) (cursor + 0x24));
    }
    while (cursor != end);
  }
  new_var = register_priority_ordered_record(0x84000000, D_004698B0, arg0, FUN_001f2570, FUN_001f2760);
  record = new_var;
  *((s32 *) (record + 0x20)) &= ~0x100;
  *((s32 *) (record + 0x20)) |= 0x100;
  header = *(*((u8 ***) ((*(*((u8 ***) (arg0 + 4)))) + 0x1C)));
  flags = 0;
  if (header != 0)
  {
    i = 0;
    if (0 < (count = *((s32 *) (header + 0x10))))
    {
      item = *((s8 **) (header + 0x1C));
      do
      {
        if ((*item) == 0x58)
        {
          flags |= 0x200;
        }
        i++;
        item += 0x20;
      }
      while (i < count);
    }
  }
  *((s32 *) (record + 0x20)) &= ~flags;
  *((s32 *) (record + 0x20)) |= flags;
  memset_001258f8(record + 0x30, 0, 0x80);
  entries = *((u8 **) ((D_0044AE80 + (region * 0x5C)) + (slot << 5)));
  if (entries != 0)
  {
    index = 0;
    if ((*((s32 *) entries)) >= 0)
    {
      do
      {
        entry = (s32 *) (entries + (index * 0x10));
        group = (*entry) - 100;
        if (group >= 0)
        {
          if (((*D_0051CD1C) + (group << 5)) != arg0)
          {
            goto group_dispatch;
          }
          data = record + 0x30;
          memset_001258f8(data, 0, 0x80);
          *((s32 **) data) = entry;
          memset_001258f8(data + 0x10, 0, 0x10);
          memset_001258f8(data + 0x20, 0, 0x10);
          goto group_dispatch;
          resume_group:
          for (; group == (((*entry) - 100) & 0xFFFFFFFF); index++)
          {
            entry += 4;
          }


        }
        else
        {
          index++;
        }
      }
      while ((*((s32 *) (entries + (index * 0x10)))) >= 0);
    }
  }
  return;
  group_dispatch:
  goto resume_group;

}

