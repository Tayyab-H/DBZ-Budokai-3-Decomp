#include "m2c_prelude.h"
void FUN_001f5cb0(void *);
extern f32 D_0051CD24[];
void FUN_002ce2a0(u8 *arg0)
{
  u8 *base;
  u8 *entry;
  s32 group;
  u32 mask;
  u8 *p;
  f32 *x;
  f32 *y;
  f32 new_var2;
  s32 index;
  f32 dt;
  f32 value;
  f32 zero;
  entry = *((u8 **) (arg0 + 0x30));
  dt = *D_0051CD24;
  base = arg0 + 0x30;
  if (entry != 0)
  {
    group = *((s32 *) entry);
    mask = 0;
    do
    {
      index = *((s32 *) (entry + 4));
      if (!((mask >> index) & 1))
      {
        p = base + ((index - 6) * 4);
        x = (f32 *) (p + 0x10);
        *x = (*x) + ((*((f32 *) (entry + 8))) * dt);
        *((f32 *) (p + 0x20)) = (*((f32 *) (p + 0x20))) + ((*((f32 *) (entry + 0xC))) * dt);
        new_var2 = *x;
        value = new_var2;
        y = (f32 *) (p + 0x20);
        if (!(value <= 1.0f))
        {
          zero = 0.0f;
          *((s32 *) x) = 0;
        }
        else
        {
          zero = 0.0f;
          if (value < zero)
          {
            *x = 1.0f;
          }
        }
        value = *y;
        if (!(value <= 1.0f))
        {
          *y = zero;
        }
        else
        {
          if (value < zero)
          {
            *y = 1.0f;
          }
        }
        mask |= 1 << (*((s32 *) (entry + 4)));
        if (mask == 0x3C00)
        {
          break;
        }
      }
      entry += 0x10;
    }
    while ((*((s32 *) entry)) == group);
  }
  if ((*((s32 *) ((*((u8 **) (arg0 + 0x10))) + 0x10))) != 0)
  {
    FUN_001f5cb0(*((u8 **) (arg0 + 0x10)));
  }
}

