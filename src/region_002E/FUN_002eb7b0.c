#include "m2c_prelude.h"

void memset_001258f8(void *, s32, s32);
s32 queue_file_read_by_id(s32, s32, s32);
extern s32 D_00457410[];
extern s32 D_00470194;
extern s32 D_00470198;
extern u8 *D_00470570;
extern void *D_00470958;
extern u8 D_005C9F80[0x68];

s32 FUN_002eb7b0(void)
{
  u8 *p = D_005C9F80;
  s32 ret = 0;
  s32 idx;
  s32 v;
  D_00470958 = p;
  memset_001258f8(p, 0, 0x68);
  idx = *(s8 *)(D_00470570 + 0x8AB6);
  if (D_00470194 != -1) {
    v = queue_file_read_by_id(D_00470194, 0, 1);
    *(s32 *)(p + 0x5C) = v;
    ret = v;
  }
  if (D_00470198 != -1) {
    v = queue_file_read_by_id(D_00470198, 0, 1);
    *(s32 *)(p + 0x60) = v;
    ret = v;
  }
  v = D_00457410[idx];
  if (v != -1) {
    v = queue_file_read_by_id(v | 0x10000, 0, 1);
    *(s32 *)(p + 0x64) = v;
    ret = v;
  }
  return ret;
}
