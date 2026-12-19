#include "m2c_prelude.h"

typedef struct SofdecSlot {
    u8 ** volatile object;
    u8 pad[0x104];
} SofdecSlot;
extern SofdecSlot D_0047E0A0[];

s32 is_sofdec_playback_inactive_or_complete(s32 arg0)
{
  s32 i;
  SofdecSlot *slot;
  s32 r;
  if (arg0 != (-1))
  {
    slot = &D_0047E0A0[arg0];
    if (slot->object == 0)
    {
      return 1;
    }
    r = (*((M2C_UNK (**)(u8 **)) (((s8 *) (*slot->object)) + 0x20)))(slot->object);
    if ((r != 0) && (r != 3))
    {
      return 0;
    }
  }
  else
  {
    i = 0;
    slot = D_0047E0A0;
    while (i <= 0)
    {
      if (slot->object != 0)
      {
        r = (*((M2C_UNK (**)(u8 **)) (((s8 *) (*slot->object)) + 0x20)))(slot->object);
        if ((r != 0) && (r != 3))
        {
          return 0;
        }
      }
      i++;
      slot++;
    }

  }
  return 1;
}

