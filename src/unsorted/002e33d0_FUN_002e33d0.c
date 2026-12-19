#include "m2c_prelude.h"

void FUN_002b5330(s32, s32, s32, s32, s32);
u8 *allocate_pool_block(s32, u32, const char *, s32);
void *memset_001258f8(void *, s32, u32);
typedef struct tcb_record tcb_record;
extern tcb_record *register_tcb(void (*frame)(tcb_record *), void (*retire)(tcb_record *), u32, u32, u32, const char *);
extern const char D_0046F450[];
extern const char D_0046F460[];
extern void FUN_002e2f30(tcb_record *);

tcb_record *FUN_002e33d0(u8 *arg0, s8 arg1)
{
  u8 *temp_v0;
  tcb_record *temp_s0;
  enum { WORK_INDEX_0 = 0, WORK_INDEX_1 = 1 };
  temp_s0 = register_tcb(&FUN_002e2f30, 0, 0x2B00, 8, 2, D_0046F450);
  *((u8 **) (((s8 *) temp_s0) + 0x30)) = (temp_v0 = allocate_pool_block(0x20, 0, D_0046F460, 0x89));
  memset_001258f8(temp_v0, 0, 0x20);
  *((s8 *) (((s8 *) temp_v0) + 0)) = arg1;
  *(s8 *)(temp_v0 + 2) = (arg0[6] & 1) ? WORK_INDEX_1 : WORK_INDEX_0;
  *((s8 *) (((s8 *) temp_v0) + 3)) = (s8) (((*((u8 *) (((s8 *) arg0) + 6))) & 2) != 0);
  *((s8 *) (temp_v0 + 3)) = (s8) ((*((s8 *) (((s8 *) temp_v0) + 3))) | ((s8) ((!((*((u8 *) (((s8 *) arg0) + 6))) & 4)) ? (0) : (2))));
  *((s8 *) (((s8 *) temp_v0) + 1)) = -1;
  *((s8 *) (((s8 *) temp_v0) + 4)) = 0;
  *((u8 **) (((s8 *) temp_v0) + 0xC)) = arg0;
  *((s8 *) (((s8 *) arg0) + 0xD)) = 3;
  FUN_002b5330(0x4000, (*((s32 *) (((s8 *) arg0) + 0x78))) + 0x446, ((*((u8 *) (((s8 *) arg0) + 6))) & 1) != 0, 0x11404000, 0);
  return temp_s0;
}
