#include "m2c_prelude.h"

void *acquire_render_record_buffer(s32, float);
void memset_001258f8(void *, s32, s32);
extern void *D_0047096C;

void FUN_002f0b00(void *arg0)
{
  void *g = D_0047096C;
  s8 *p;
  *((void **) (((s8 *) arg0) + 0x94)) = p = acquire_render_record_buffer(0, 0.0f);
  memset_001258f8(p, 0, 0x60);
  *(s32 *)(p + 4) = 3;
  *(s32 *)(p + 0x10) = *(s32 *)((s8 *)g + 0x10);
  *(s32 *)(p + 0x14) = 0x5000;
  *(s16 *)(p + 0x18) = 1;
  *(s16 *)(p + 0x1A) = 0;
  *(s32 *)(p + 8) = 1;
  *(s32 *)(p + 0xC) = 3;
  *(s32 *)(p + 0x20) = 0;
  *(s32 *)(p + 0x24) = 0;
  *(s32 *)(p + 0x28) = 0;
  *(s32 *)(p + 0x2C) = 0x3F800000;
  *(s32 *)(p + 0x34) = 0;
  *(s32 *)(p + 0x3C) = 0;
  *(s32 *)(p + 0x30) = 0;
  *(s32 *)(p + 0x38) = 0;
  *(s32 *)(p + 0x44) = 0;
  *(s32 *)(p + 0x40) = 0;
  *(s32 *)(p + 0x48) = 0;
  *(s32 *)(p + 0x4C) = 0;
  *(s32 *)(p + 0x50) = 0x3F800000;
  *(s32 *)(p + 0x54) = 0x3F800000;
  *(s32 *)(p + 0x58) = 0x3F800000;
  *(s32 *)(p + 0x5C) = 0x3F800000;
}
