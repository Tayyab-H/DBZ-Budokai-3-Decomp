#include "m2c_prelude.h"

typedef struct {
    s32 unk0;
    s32 index;
    s32 unk8;
    s32 current;
    s32 previous;
    s32 next;
    u8 rest[0x28];
} State;

s32 FUN_002eb7b0(u8 *);
void *memset_001258f8(void *, s32, u32);
extern s32 D_00456570[];
extern s32 D_00456574[];
extern u8 *D_00470570;
extern State *volatile D_0047091C;
extern u8 D_005C2010[];

s32 FUN_002cc760(u8 *arg0)
{
    State *state;
    s32 result = 0;
    if (*(s16 *)(arg0 + 0x152) == 4) {
        state = (State *)D_005C2010;
        D_0047091C = state;
        memset_001258f8(D_0047091C, 0, 0x40);
        state->index = *(s8 *)(D_00470570 + 0x8AB6);
        state->previous = D_00456570[state->index];
        state->current = state->previous;
        if (state->current == 1) {
            state->next = state->current;
        } else {
            state->next = D_00456574[state->index];
        }
        result = FUN_002eb7b0(arg0);
    } else {
        D_0047091C = 0;
    }
    return result;
}
