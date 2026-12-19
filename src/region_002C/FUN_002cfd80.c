#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;
tcb_record *register_tcb(void (*frame)(tcb_record *), void (*retire)(tcb_record *), u32 priority, u32 match_mask, u32 match_value, const char *name);
extern void FUN_002cfa90(tcb_record *);
extern char D_0046F260[];

void FUN_002cfd80(s32 arg0)
{
  *((s32 *) (((s8 *) register_tcb(&FUN_002cfa90, 0, 0, 0, 0, D_0046F260)) + 0x30)) = arg0;
}
