#include "m2c_prelude.h"

typedef struct {
    s32 port;
    s32 slot;
    u8 state[0x18];
    u8 direct[8];
    u8 trailing[4];
} PadRuntime;
typedef struct {
    u32 flags;
    u8 remaining[0xB4];
} PadFlags;
extern PadRuntime D_00493580[];
extern PadFlags D_00493074[];
s32 pad_set_act_direct(s32, s32, const u8 *);
void FUN_001a36e0(s32 index, u8 enabled)
{
    if (!(D_00493074[index].flags & 1)) {
        if ((u32)enabled)
            enabled = 1;
        D_00493580[index].direct[0] = enabled;
        pad_set_act_direct(D_00493580[index].port, D_00493580[index].slot,
                           D_00493580[index].direct);
    }
}
