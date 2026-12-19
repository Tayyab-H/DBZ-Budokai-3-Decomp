#include "m2c_prelude.h"

void FUN_001a8640();
void register_tcb(void *fn, s32 a, s32 b, s32 c, s32 d, void *e);
void retire_tcb_records_by_masks(s32 a, s32 b, s32 c);
extern void FUN_001a8300();
extern u8 D_004681D0[];

void FUN_001a8850(void)
{
  retire_tcb_records_by_masks(0x20, 0x20000000, 1);
  register_tcb(&FUN_001a8300, 0, 0x5500, 0x20, 0x20000002, D_004681D0);
  FUN_001a8640();
}
