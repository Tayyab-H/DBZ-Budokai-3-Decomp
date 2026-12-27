#include "m2c_prelude.h"
void *memset_001258f8(void *, s32, s32);

u8 *register_tcb(void (*)(u8 *),void (*)(u8 *),u32,u32,u32,const char *);
typedef struct { float x, y, z, w; } Vec;
extern Vec D_00456310;
extern Vec D_00456320;
extern char D_0046EEC8[];
extern void FUN_002c03b0(u8 *);

u8 *FUN_002c0510(void *arg0, s32 arg1, const Vec *arg2)
{
  Vec fallback;
  Vec rotation;
  s16 priority;
  u8 *task;
  u8 *payload;
  const Vec *position;
  fallback = D_00456310;
  rotation = D_00456320;
  position = arg2;
  priority=(s16)arg1;
  task = register_tcb(&FUN_002c03b0, 0, priority, 8, 2, D_0046EEC8);
  payload = task + 0x30;
  memset_001258f8(payload, 0, 0x40);
  if (position == 0)
  {
    position=&fallback;
  }
  {
    u8 *vu_ptr0 = payload + 0x20;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(position)
sqc2 vf1, 0(vu_ptr0)
}
  }
  ((Vec *) (payload + 0x20))->w = 1.0f;
  {
    u8 *vu_ptr1 = payload + 0x30;
    u8 *vu_ptr0 = (u8 *)&rotation;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(vu_ptr0)
sqc2 vf1, 0(vu_ptr1)
}
  }
  *((void **) (payload + 4))=arg0;
  *((s16 *) (payload + 8)) = 2;
  *((f32 *) (payload + 0x18)) = 1.0f;
  *((f32 *) (payload + 0x1C)) = 1.0f;
  *((s32 *) (payload + 0xC)) = -1;
  *((s32 *) (payload + 0x10)) = -1;
  *((s32 *) (payload + 0x14)) = -1;
  return task;
}



