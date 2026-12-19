typedef signed int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef struct Inner { u8 pad[0x10]; s32 count; u8 pad14[8]; s8 *arr; } Inner;
extern s32 D_0051CD14[];
extern s32 D_0051CD20[];
extern char D_004698C0[];
extern void FUN_001f2fd0(void);
extern void FUN_001f3180(void);
extern u8 *register_priority_ordered_record(s32, void *, void *, void (*)(void), void (*)(void));

void register_bg_callback_records_for_later_context_range(void)
{
  u8 *state;
  s32 index;
  u8 *temp_s2;
  u8 *temp_v0;
  s32 offset;
  s32 end;
  Inner *v1;
  s32 flags;
  s32 i;
  s8 *p;
  state = *(u8 **)((s8 *)(*D_0051CD14 + *D_0051CD20 * 0x24) + 4);
  index = *(s32 *)(state + 0x80) + *(s32 *)(state + 0x84);
  end = *(s32 *)(state + 0x8C) + index;
  if (index < end)
  {
    offset = index * 32;
    do
    {
    temp_s2 = *(u8 **)((s8 *)(*D_0051CD14 + *D_0051CD20 * 0x24) + 0xC) + offset;
    temp_v0 = register_priority_ordered_record(0x81000000, D_004698C0, temp_s2, FUN_001f2fd0, FUN_001f3180);
    *(s32 *)(temp_v0 + 0x20) &= ~0x40;
    *(s32 *)(temp_v0 + 0x20) |= 0x40;
    v1 = **(Inner ***)(**(u8 ***)(temp_s2 + 4) + 0x1C);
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
    index++;
    offset += 32;
    } while (index < end);
  }
}
