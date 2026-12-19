#include "m2c_prelude.h"

void FUN_0027e070();
void FUN_0027e120(s32);
void FUN_00307c00(void *);
void release_file_request(s32, s32);
void release_pool_block(void *);
void retire_tcb_record(s32);

typedef struct { void *p0; void *p4; s32 a8; } S1;
typedef struct { s32 a0; s32 a4; s32 a8; u8 *aC; s32 a10; } S0;
extern S0 *D_00470988;

void FUN_00308860(void)
{
  S0 *s0 = D_00470988;
  void **s2;
  S1 *s1;
  if (s0 != 0)
  {
    s2 = (void **)(s0->aC + 0x30);
    s1 = *s2;
    if (s1->a8 != 0)
      FUN_0027e120(s1->a8);
    FUN_0027e070();
    release_pool_block(s1);
    FUN_00307c00(s2);
    if (s0->a0 != 0)
      release_file_request(s0->a0, 0);
    if (s0->a4 != 0)
      release_file_request(s0->a4, 0);
    if (s1->p0 != 0)
      release_pool_block(s1->p0);
    if (s1->p4 != 0)
      release_pool_block(s1->p4);
    if (s0->a8 != 0)
      retire_tcb_record(s0->a8);
    if (s0->a10 != 0)
      retire_tcb_record(s0->a10);
    retire_tcb_record((s32)s0->aC);
    release_pool_block(s0);
    D_00470988 = 0;
  }
}
