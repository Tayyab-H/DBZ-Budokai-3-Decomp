#include "m2c_prelude.h"

typedef struct ComparePanelState {
    u8 padding_00[0x2c];
    s32 state;
    s32 value;
} ComparePanelState;

extern u8 *D_0058D4E8[];

s32 FUN_0025ade0(void *owner, u8 *message)
{
    s32 *payload = *(s32 **)(message + 0x2c);
    s32 value;
    owner = D_0058D4E8[0];
    value = payload[0];
    if (owner != 0) {
        ComparePanelState *state = (ComparePanelState *)((u8 *)owner + 0x30);
        if (state->state < 5) {
            state->value = value;
        }
    }
    return 1;
}