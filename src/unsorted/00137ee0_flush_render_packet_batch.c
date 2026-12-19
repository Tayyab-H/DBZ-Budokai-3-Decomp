#include "m2c_prelude.h"

void enqueue_dma_transfer();
extern volatile s32 D_00470270;
extern volatile u32 D_00470278;
extern u8 *D_0047027C;
extern s16 *volatile D_00470280;
extern volatile s32 D_0047028C;
extern volatile s32 D_00470290;
extern volatile s32 D_00470294;
extern volatile s32 D_00470298;

void flush_render_packet_batch(void)
{
  s16 *q;
  u8 *p;
  if (D_00470270 != -1)
  {
    if (D_00470270 & 1)
    {
      q = D_00470280;
      *q = D_00470290;
      p = D_0047027C;
      *(s8 *)(p + 0xE) = D_00470294;
      *(s32 *)(p + 0x14) = D_00470298;
    }
    else
    {
      q = D_00470280;
      *q = D_00470290;
      p = D_0047027C;
      *(s16 *)(p + 0xC) = D_00470294;
      *(s16 *)(p + 0x10) = D_00470298 | 0x8000;
    }
    if (D_00470278 != 0 && D_0047028C == 0)
    {
      enqueue_dma_transfer(0, 1, 1, 1, (u64)(D_00470278 & 0xFFFFFFF), 0, 0, 0);
    }
    D_00470270 = -1;
  }
}
