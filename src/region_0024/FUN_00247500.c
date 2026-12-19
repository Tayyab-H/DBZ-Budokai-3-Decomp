#include "m2c_prelude.h"
typedef struct { char pad0[0x14]; s32 a; char pad18[4]; s32 b; char pad20[10]; s16 c, d; char pad2e[8]; s16 e; s32 f; } State;
extern State D_0058CAB0[], D_0058CF30[];
extern char D_0046AD80[], D_0046AD88[];
extern void FUN_002454b0(void), FUN_002453d0(void);
extern void register_tcb(void (*)(void), void *, int, int, int, void *);
extern void FUN_00248cc0(void), FUN_00252b60(void), FUN_0025be50(void), FUN_002ca4a0(void);
static inline void init(State *p) {
 p->a = -1; p->b = -1; p->f = -1; p->c = 0; p->d = 0; p->e = 0;
}
void FUN_00247500(void)
{
  State (*new_var2)[];
  State (*new_var3)[];
  init(*(new_var2 = &D_0058CAB0));
  init(*(new_var3 = &D_0058CF30));
  register_tcb(FUN_002454b0, 0, 0x5900, 0x400, 0x800002, D_0046AD80);
  register_tcb(FUN_002453d0, 0, 0x3710, 0x400, 0x800002, D_0046AD88);
  FUN_00248cc0();
  FUN_00252b60();
  FUN_0025be50();
  FUN_002ca4a0();
}

