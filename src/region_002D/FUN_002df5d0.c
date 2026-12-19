#include "m2c_prelude.h"

void FUN_001ef510(void *, s32);
void FUN_001f0790(void);
void FUN_002de910(void);
void FUN_002df100(void);
s32 FUN_002e3ed0(void);
void adjust_gs_display_origin(s32, s32);
void *allocate_pool_block(s32, s32, void *, s32);
void memcpy_00125740(void *, void *, s32);
void release_pool_block(void *);
void retire_tcb_record(s32);
extern s32 D_0046F3C8[];
extern u8 *D_00470934;
extern s8 D_004B4B63[];
typedef struct { u8 pad[0x1E]; s16 a; s16 b; } S5DC;
extern u8 D_004E05DC[];
extern u8 D_0058F680[];
extern void FUN_002dd2b0();

typedef struct tcb_record tcb_record;

void FUN_002df5d0(tcb_record *task)
{
  u8 *s0;
  void *p;
  s32 v;
  (void)task;
  s0 = D_00470934;
  v = FUN_002e3ed0();
  switch (v) {
  case 4:
      p = allocate_pool_block(0xD680, 0, D_0046F3C8, 0x733);
      memcpy_00125740(p, D_0058F680 + *D_004B4B63 * 0xD680, 0xD680);
      FUN_001ef510(p, 0xD680);
      release_pool_block(p);
  break;
  case 5: case 3: break;
  default: return;
  }
  FUN_001f0790();
  if (*(s32 *)(s0 + 0x324) != 0)
  {
    retire_tcb_record(*(s32 *)(s0 + 0x324));
    *(s32 *)(s0 + 0x324) = 0;
  }
  FUN_002df100();
  FUN_002de910();
  { S5DC *q = (S5DC *)D_004E05DC; adjust_gs_display_origin(q->a, q->b); }
  *(void **)(s0 + 0x344) = (void *)FUN_002dd2b0;
}
