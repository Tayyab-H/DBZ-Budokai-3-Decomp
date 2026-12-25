#include "m2c_prelude.h"
typedef struct {
    u8 prefix[0xa4]; s8 rank; u8 gap[4]; s8 special; s8 count; u8 other;
    s32 direct; u8 gap_b0[8]; s64 mapped;
} InputState;
extern const s16 D_0046B560[38];
extern u8 D_004B4B40[];
extern s64 D_004B4B48[];
extern s32 D_004B4B50[];
void rebuild_input_state_from_snapshot(InputState *state, u8 *input)
{
    s32 i;
    s32 bit_index;
    InputState *singleton;
    s32 slot;
    state->rank=0;
    state->mapped=0;
    state->direct=0;
    state->count=0;
    state->special=0;
    if (input[0x200] && state->rank < 0) state->rank=0;
    if (input[0x201] && state->rank <= 0) state->rank=1;
    if (input[0x202] && state->rank < 2) state->rank=2;
    if (input[0x203] && state->rank < 3) state->rank=3;
    i=0x1f0;
    do {
        if (!input[i]) break;
        ++i;
        ++state->count;
    } while (i<=0x1fb);
    for (bit_index=0x1c9;bit_index<=0x1ee;++bit_index) {
        if (input[bit_index]) state->mapped |= (s64)1 << D_0046B560[bit_index-0x1c9];
    }
    singleton=(InputState *)D_004B4B40;
    if (state==singleton) {
        s64 mapped = state->mapped;
        *D_004B4B48 |= mapped;
    }
    if (input[0x204]) {
        state->special=1;
        input[0x210]=1;
    }
    for (slot=0x205;slot<=0x210;++slot) {
        if (input[slot]) {
            state->direct |= 1 << (slot-0x205);
            if (state==singleton) {
                s32 direct = state->direct;
                *D_004B4B50 |= direct;
            }
        }
    }
}
