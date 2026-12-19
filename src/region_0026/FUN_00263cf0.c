#include "m2c_prelude.h"
typedef struct { float x, y, z, w; } Vec;
void FUN_00136e80(int, void *, int, int, int);
void append_vu_transform_packet(Vec *);
void flush_render_packet_batch(void);
typedef struct { s128 q; } Block;
extern Block D_00452B60[];
extern float D_0047042C, D_00470430;
extern s32 D_00470758;
void FUN_00263cf0(void)
{
  Vec v;
  Block data = *D_00452B60;
  switch (D_00470758)
  {
    case 0:
      if (D_00470758 == 0)
      {
      }
      return;

    case 1:
    case 2:

    case 3:
      goto render;
    default:
      return;
  }
render:
      FUN_00136e80(0x900, &data, -1, 0x44, 0);
      v.x = 0.0f;
      v.y = 0.0f;
      v.z = 0.0f;
      v.w = 1.0f;
      append_vu_transform_packet(&v);
      v.x = D_0047042C;
      v.y = D_00470430;
      append_vu_transform_packet(&v);
      flush_render_packet_batch();

}

