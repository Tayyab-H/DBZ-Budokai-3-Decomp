#include "m2c_prelude.h"

u8 *register_priority_ordered_record();
extern M2C_UNK D_004698C0[];
extern s32 D_0051CD14[];
extern s32 D_0051CD20[];
extern void FUN_001f2fd0();
extern void FUN_001f3180();

typedef struct { u8 pad[0x10]; s32 count; u8 pad2[8]; s8 *arr; } Inner;

void register_bg_callback_record_for_index(s32 arg0)
{
  u8 *temp_s0;
  u8 *temp_v0;
  Inner *v1;
  s32 flags;
  s32 i;
  s8 *p;
  temp_s0 = (u8 *)(*(s32 *)((s8 *)(*D_0051CD14 + *D_0051CD20 * 0x24) + 0xC) + arg0 * 32);
  temp_v0 = register_priority_ordered_record(0x81000000, D_004698C0, temp_s0, FUN_001f2fd0, FUN_001f3180);
  *(s32 *)(temp_v0 + 0x20) &= ~0x40;
  *(s32 *)(temp_v0 + 0x20) |= 0x40;
  v1 = **(Inner ***)(**(u8 ***)(temp_s0 + 4) + 0x1C);
  flags = 0;
  if (v1 != 0)
  {
    i = 0;
    if (i < v1->count)
    {
      p = v1->arr;
      do
      {
        if (*p == 0x58)
          flags |= 0x200;
        i++;
        p += 0x20;
      } while (i < v1->count);
    }
  }
  *(s32 *)(temp_v0 + 0x20) &= ~flags;
  *(s32 *)(temp_v0 + 0x20) |= flags;
}
