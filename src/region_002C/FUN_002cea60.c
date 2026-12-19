#include "m2c_prelude.h"
M2C_UNK FUN_001f5b70();
u8 *get_context_record_by_index();
s32 get_resource_header_entry();
M2C_UNK memset_001258f8();
u8 *register_priority_ordered_record();
extern u8 D_0044AE80[];
extern u8 D_0046F250[];
extern s32 D_0051CCE0[], D_0051CD0C[], D_0051CD20[];
extern void FUN_002ce980();
extern void FUN_002ce7e0();

void FUN_002cea60(void)
{
  s32 resource;
  u8 *context;
  u8 *record;
  u8 *entries;
  s32 index;
  s32 group;
  s32 *entry;
  u8 *data;
  resource = *D_0051CD0C;
  context = get_context_record_by_index(0, 1);
  *((s16 *) ((*((u8 **) (context + 0x10))) + 0xE)) = 2;
  *(*((s32 **) (context + 0x10))) = get_resource_header_entry(resource, 0x27F);
  FUN_001f5b70(context);
  record = register_priority_ordered_record(0x84000000, D_0046F250, context, FUN_002ce980, FUN_002ce7e0);
  *((s32 *) (record + 0x20)) &= ~0x100;
  *((s32 *) (record + 0x20)) |= 0x100;
  memset_001258f8(record + 0x30, 0, 0x80);
  entries = *((u8 **) ((D_0044AE80 + ((*D_0051CCE0) * 0x5C)) + ((*D_0051CD20) << 5)));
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
          if (get_context_record_by_index(0, group) != context)
          {
            goto group_dispatch;
          }
          {
            data = record + 0x30;
            memset_001258f8(data, 0, 0x80);
            *((s32 **) data) = entry;
            memset_001258f8(data + 0x10, 0, 0x10);
            memset_001258f8(data + 0x20, 0, 0x10);
          }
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

