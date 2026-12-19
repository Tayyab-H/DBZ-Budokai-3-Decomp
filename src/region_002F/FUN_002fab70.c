#include "m2c_prelude.h"

void FUN_00143d60(s32, s32, s32, s32);
void FUN_00143f20(s32, s32, f32);
void prepare_and_render_timeline_record(s32, f32);
extern f32 D_004703BC;
extern u8 *D_00470974;
extern f32 D_004E0614[];

void FUN_002fab70(void)
{
  u8 *records;
  u8 *entry;
  u8 *state;
  s32 total;
  u8 *entries;
  s32 i;
  s32 index;
  total = 0;
  i = 0;
  records = *((u8 **) (D_00470974 + 0x34));
  entry = (*((u8 **) (D_00470974 + 0x40))) + 0x30;
  state = D_00470974 + 0x28C;
  entries = entry;
  do
  {
    entry = entries + i;
    index = *((s8 *) (entry + 0xC));
    if (index < 0)
    {
      return;
    }
    prepare_and_render_timeline_record((*((s32 **) (records + 0x1C)))[index], D_004703BC * ((f32) ((*((s32 *) (state + 8))) - total)));
    if ((D_004703BC * ((f32) ((*((s32 *) (state + 8))) - total))) == 10.0f)
    {
      FUN_00143f20(1, 0, *D_004E0614);
      if (!((*D_004E0614) <= 0.0f))
      {
        FUN_00143d60(1, 0, 8, 0);
      }
    }
    total += *((s8 *) (entry + 0x16));
    i++;
  }
  while (i < 10);
}

