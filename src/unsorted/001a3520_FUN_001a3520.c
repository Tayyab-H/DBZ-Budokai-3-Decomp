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
s32 FUN_001a3940(s32);
void FUN_001a3ef0(s32);

void FUN_001a3520(void)
{
    s32 index;
    for (index = 0; index < 8; ++index) {
        if (FUN_001a3940(index))
            FUN_001a3ef0(index);
    }
    for (index = 0; index < 8; ++index) {
        pad_set_act_direct(D_00493580[index].port, D_00493580[index].slot,
                           D_00493580[index].direct);
    }
}
