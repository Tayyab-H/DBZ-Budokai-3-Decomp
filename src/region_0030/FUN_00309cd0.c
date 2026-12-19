#include "m2c_prelude.h"
#include "chooser_tcb.h"

s32 allocate_pool_block(s32, s32, void *, s32);
void memset_001258f8(s32, s32, s32);
tcb_record *register_tcb(ChooserFrame, ChooserFrame, u32, u32, u32, const char *);
void set_global_flag_004705F8(void);
extern char D_0046FAC0[];
extern char D_0046FAE0[];
extern u8 *D_0047098C;
extern void FUN_00309680(tcb_record *);

void FUN_00309cd0(void)
{
  void *p;
  s32 *q;
  s32 v;
  p = D_0047098C;
  {
    tcb_record *t = register_tcb(&FUN_00309680, 0, 0x2000, 8, 2, D_0046FAC0);
    *(void **)((u8 *)p + 0x8) = t;
    q = (s32 *)&t->rest[1];
    q[1] = 0xA;
  }
  v = allocate_pool_block(0x20, 0, D_0046FAE0, 0x9c);
  *q = v;
  memset_001258f8(v, 0, 0x20);
  set_global_flag_004705F8();
}
