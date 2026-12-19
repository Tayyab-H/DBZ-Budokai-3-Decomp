#include "m2c_prelude.h"
#include "chooser_tcb.h"

s32 allocate_pool_block(s32, s32, void *, s32);
void memset_001258f8(s32, s32, s32);
tcb_record *register_tcb(ChooserFrame, ChooserFrame, u32, u32, u32, const char *);
void set_global_flag_004705F8(void);
extern const char D_0046FB40[];
extern char D_0046FB60[];
extern void *D_00470990;
extern void FUN_0030aa40(tcb_record *);

void FUN_0030b020(void)
{
  void *p;
  s32 *q;
  s32 v;
  p = D_00470990;
  {
    u8 *t = (u8 *)register_tcb(&FUN_0030aa40, 0, 0x2000, 8, 2, D_0046FB40);
    *(void **)((u8 *)p + 0xC) = t;
    q = (s32 *)(t + 0x30);
    q[1] = 0xA;
  }
  v = allocate_pool_block(0x28, 0, D_0046FB60, 0x95);
  *q = v;
  memset_001258f8(v, 0, 0x28);
  set_global_flag_004705F8();
}
