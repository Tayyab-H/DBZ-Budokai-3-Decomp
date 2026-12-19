#include "m2c_prelude.h"
void FUN_00298e00(s32);
void FUN_00298e10(s32);
typedef struct { u8 pad[0x11C0]; u8 vec[16]; s32 value; u8 tail[0x3C]; } Entry;
typedef struct { u8 pad[0x80]; Entry entries[38]; u8 rest[0x10]; s8 selector; } State;
typedef struct { u8 vec[16]; s32 value; } Source;
extern State D_004E6560;
extern s32 D_00511768[];
extern Source D_005AB3A0;
void FUN_002a93e0(void)
{
  State *base;
  State *base2;
  Source *source;
  Source *source2;
  Entry *entry;
  Entry *entry2;
  u8 *src;
  u8 *dst;
  s32 value;
  base2 = (base = &D_004E6560);
  source2 = (source = &D_005AB3A0);
  value = source2->value;
  entry = &base->entries[base2->selector];
  entry2 = entry;
  src = source->vec;
  dst = entry2->vec;
  /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  entry2->value = value;
  FUN_00298e10(-1);
  FUN_00298e00(-1);
  D_00511768[0] = 0;
}
