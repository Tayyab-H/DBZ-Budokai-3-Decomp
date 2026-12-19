#include "m2c_prelude.h"

typedef struct PadRuntime {
    s32 port;
    s32 slot;
    u8 state[0x18];
    u8 direct[8];
    u8 trailing[4];
} PadRuntime;

extern PadRuntime D_00493580[];
s32 pad_set_act_direct(s32, s32, const u8 *);
void *memset_001258f8(void *, s32, u32);

void FUN_001a3610(s32 index)
{
    memset_001258f8(D_00493580[index].direct, 0, 8);
    pad_set_act_direct(D_00493580[index].port, D_00493580[index].slot,
                       D_00493580[index].direct);
}
