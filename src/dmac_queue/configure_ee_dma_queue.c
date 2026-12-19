#include "m2c_prelude.h"

extern u8 D_0047E080[];

void configure_ee_dma_queue(s32 arg0, s16 arg1)
{
  void *temp_v1;
  temp_v1 = (D_0047E080) + (arg0 * 0xC);
  *((s16 *) (((s8 *) temp_v1) + 0)) = arg1;
  *((s16 *) (((s8 *) temp_v1) + 2)) = 0;
  *((s16 *) (((s8 *) temp_v1) + 4)) = 0;
  *((s16 *) (((s8 *) temp_v1) + 6)) = 0;
  *((s16 *) (((s8 *) temp_v1) + 8)) = 0;
  *((s16 *) (((s8 *) temp_v1) + 0xA)) = 0;
}

