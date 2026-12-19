#include "m2c_prelude.h"
extern u8 D_005ABA80[];
extern void update_mapped_short_track_values(void *, s32, f32);

s32 FUN_002ac3d0(u8 *arg0, void *context)
{
  f32 value;
  u8 *owner = *((u8 **) arg0);
  f32 limit = *((f32 *) (arg0 + 0x30));
  u8 *track = (D_005ABA80 + ((*((s32 *) owner)) * 0x8380)) + ((*((s8 *) (arg0 + 0x2A))) * 0x20E0);
  if ((*((s32 *) (owner + 0xC))) != 3)
  {
    *((f32 *) (arg0 + 0x2C)) += *((f32 *) (arg0 + 0x38));
    if ((*((s8 *) (arg0 + 0x2B))) == 1)
    {
      limit -= 1.0f;
      if (!(*((f32 *) (arg0 + 0x2C)) <= limit))
      {
        *((f32 *) (arg0 + 0x2C)) -= limit;
        --(*((s8 *) (arg0 + 0x2B)));
        *((s32 *) (arg0 + 0x10)) = 0;
        return 1;
      }
    }
    else
    {
      value = *((f32 *) (arg0 + 0x2C));
      if (!(value < limit))
      {
        *((f32 *) (arg0 + 0x2C)) = value - limit;
        if ((*((s8 *) (arg0 + 0x2B))) != (-1))
        {
          --(*((s8 *) (arg0 + 0x2B)));
          if ((*((s8 *) (arg0 + 0x2B))) <= 0)
          {
            *((s32 *) (arg0 + 0x10)) = 0;
            return 1;
          }
        }
      }
    }
    if (*((s8 *) (track + 0x20A2)))
    {
      update_mapped_short_track_values(track + 0x40, *((s32 *) (arg0 + 0x34)), (f32) ((s32) (*((f32 *) (arg0 + 0x2C)))));
    }
    else
    {
      update_mapped_short_track_values(track + 0x40, *((s32 *) (arg0 + 0x34)), *((f32 *) (arg0 + 0x2C)));
    }
  }
  return 3;
}
