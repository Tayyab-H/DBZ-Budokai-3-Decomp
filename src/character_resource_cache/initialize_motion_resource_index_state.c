#include "m2c_prelude.h"

void memset_001258f8(void *, s32, s32);

void initialize_motion_resource_index_state(u8 *arg0, s32 arg1, s32 arg2)
{
  s32 v;
  u8 *p;
  memset_001258f8(arg0, 0, 0x60);
  v = -1;
  *(s8 *)(arg0 + 0x4E) = v;
  *(s8 *)(arg0 + 0x4C) = v;
  *(s32 *)(arg0 + 0x50) = v;
  *(s32 *)(arg0 + 0x54) = 0xBF800000;
  *(s8 *)(arg0 + 0x4D) = v;
  *(s8 *)(arg0 + 0x4F) = v;
  *(s32 *)(arg0 + 0x58) = v;
  *(s32 *)(arg0 + 0x5C) = 0xBF800000;
  *(s32 *)(arg0 + 0) = arg1;
  if (arg1 != 0)
  {
    *(s32 *)(arg0 + 4) = arg2;
    p = (*(u8 ***)arg0)[arg2 + 0x11B];
    v = p ? *(s32 *)(p + 0x10) : v;
    *(s32 *)(arg0 + 8) = v / 6;
  }
}
