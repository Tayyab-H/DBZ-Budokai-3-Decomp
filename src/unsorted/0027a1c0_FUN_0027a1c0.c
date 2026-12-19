#include "m2c_prelude.h"

typedef void (*PreviewCallback)(u8 *);
extern void FUN_002794d0(u8 *);
extern u8 *D_0047080C;

void FUN_0027a1c0(s32 arg0, s32 arg1)
{
  u8 *entry;
  s32 count;
  s32 i;
  u8 *p;
  u8 *dest;

  count = 0;
  i = 0;
  entry = (D_0047080C + ((*((u32 *) (D_0047080C + 0x50))) * 0x20)) + 0x58;
  p = entry;
  do
  {
    if ((*((s32 *) (p + 8))) > 0)
    {
      count++;
    }
    i++;
    p += 4;
  }
  while (i < 4);
  if ((*((s32 *) (entry + 4))) < count)
  {
    *((s32 *) (entry + 4)) = count;
    *((s32 *) entry) = count;
    if ((*((s32 *) entry)) > 3)
    {
      *((s32 *) entry) = 3;
    }
  }
  *((s32 *) (entry + 0x18)) = arg0;
  *((s32 *) (entry + 0x1C)) = arg1;
  dest = *((u8 **) (D_0047080C + 0x20));
  *((PreviewCallback *) (dest + 0x1C)) =
      FUN_002794d0 == 0 ? (PreviewCallback)0 : FUN_002794d0;
}
