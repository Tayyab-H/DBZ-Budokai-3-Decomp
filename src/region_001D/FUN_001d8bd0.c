#include "m2c_prelude.h"

extern void FUN_001d7290();
extern void FUN_001d7280();
extern u8 D_004694E0[];
typedef struct LocalTcb {
    u8 pad[0x30];
    s32 index;
    s8 first;
    u8 second;
    u8 pad36[2];
    s32 zero;
    f32 value;
} LocalTcb;
extern LocalTcb *register_tcb(void (*)(), void (*)(), s32, s32, u32, void *);

void FUN_001d8bd0(u8 *arg0, s8 arg1, unsigned short arg2, f32 fparg0)
{
    u32 mask;
    LocalTcb *tcb;
    if (*(s16 *)(arg0 + 0x13A4) > -1) {
        switch (*(s32 *)(arg0 + 0x1350)) {
        case 0: mask = 0x40000180; break;
        case 1: mask = 0x40000280; break;
        case 2: mask = 0x40000480; break;
        case 3: mask = 0x40000880; break;
        }
        tcb = register_tcb(FUN_001d7290, FUN_001d7280, 0x5380, 0x20, mask, D_004694E0);
        tcb->index = *(s16 *)(arg0 + 0x13A4);
        tcb->zero = 0;
        tcb->value = fparg0;
        tcb->first = arg1;
        tcb->second = arg2;
    }
}
