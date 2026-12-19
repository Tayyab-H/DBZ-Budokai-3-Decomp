#include "m2c_prelude.h"

void FUN_002b5ef0(void);
void FUN_00305910(void);
void release_pool_block(void *);
void retire_tcb_record(s32);
extern s32 *D_0047097C;
extern u8 D_004E066D[];
extern u8 D_004E6560[];
extern u8 D_00511479[];

void FUN_003070a0(void)
{
  s32 *s0;
  u8 *base;
  s32 idx;
  s0 = D_0047097C;
  base = D_004E6560;
  idx = (s0 + 5)[s0[8]];
  if (D_00511479[idx] < D_004E066D[idx * 40])
  {
    (base + 0x2AF19)[idx]++;
  }
  FUN_00305910();
  if (s0[0] != 0)
  {
    retire_tcb_record(s0[0]);
    s0[0] = 0;
  }
  if (D_0047097C != 0)
  {
    release_pool_block(D_0047097C);
    D_0047097C = 0;
  }
  FUN_002b5ef0();
}
