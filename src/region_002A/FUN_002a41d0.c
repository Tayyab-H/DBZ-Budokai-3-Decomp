#include "m2c_prelude.h"

void release_file_request(void *, s32);
void release_file_work_reference(void *);
extern u8 D_005AB610[];

s32 FUN_002a41d0(u8 *arg0, u8 *arg1)
{
  u8 *s2 = *(u8 **)(arg0 + 0x1C);
  s32 *p = *(s32 **)arg0;
  s32 a = *(s32 *)(*(u8 **)(arg1 + 0x2C) + 4);
  s32 s1;
  u8 *s0;
  u8 *e;
  if (*(s16 *)(s2 + 4) != 3)
    return 3;
  s0 = *(u8 **)(s2 + 0x40);
  e = D_005AB610 + *p * 0xF0 + a * 0x18;
  s1 = *(s32 *)(s0 + 0x50);
  if (*(void **)(e + 0xC) != 0) {
    release_file_work_reference(*(void **)(e + 0xC));
    *(void **)(e + 0xC) = 0;
  }
  *(u8 **)(e + 0xC) = s0;
  *(s32 *)(e + 0x14) = s1;
  *(s32 *)(arg0 + 0x10) = 0;
  *(void **)(s2 + 0x40) = 0;
  release_file_request(s2, 0);
  if (*(void **)(arg0 + 0x18) != 0)
    release_file_request(*(void **)(arg0 + 0x18), 0);
  *(void **)(arg0 + 0x18) = 0;
  *(void **)(arg0 + 0x1C) = 0;
  return 1;
}
