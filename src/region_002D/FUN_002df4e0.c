#include "m2c_prelude.h"
extern void *D_00470934;
extern s16 D_004E05DC[];
extern u8 D_0051168A[];
extern u8 D_004E6560[];

void FUN_002df4e0(void)
{
  u8 *p = D_00470934;
  s16 *values = D_004E05DC;
  u8 *data;
  s16 value = values[2];
  s32 count;
  if (value == 60)
  {
    *((s16 *) (p + 0x3E8)) = 0;
  }
  else
  {
    if (value == 90)
    {
      *((s16 *) (p + 0x3E8)) = 1;
    }
    else
    {
      if (value == 120)
      {
        *((s16 *) (p + 0x3E8)) = 2;
      }
      else
      {
        if (value == 180)
        {
          *((s16 *) (p + 0x3E8)) = 3;
        }
        else
        {
          *((s16 *) (p + 0x3E8)) = 4;
        }
      }
    }
  }
  *((s16 **) (p + 0x3D0)) = values;
  *((s16 **) (p + 0x3D4)) = (s16 *) (p + 0x3E8);
  *((s16 **) (p + 0x3D8)) = values + 1;
  data = D_004E6560;
  count = 5;
  if (D_0051168A[0] > 0)
  {
    count = 6;
    if (data[0x2B12B] > 0)
    {
      count = 7;
      if (data[0x2B12C] > 0)
      {
        count = 8;
      }
    }
  }
  *((s32 *) (p + 0x3DC)) = count;
  *((s32 *) (p + 0x3E0)) = 5;
  *((s32 *) (p + 0x3E4)) = 5;
}

