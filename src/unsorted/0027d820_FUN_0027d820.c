#include "m2c_prelude.h"

extern s32 D_00495B60[], D_00495B64[], D_00495B68[], D_00495B6C[];
extern s8 D_004B4B40[], D_004B4B41[], D_004B4B59[];
extern s8 D_0058F660[];

void FUN_0027d820(s32 force_reset)
{
    s16 mode = D_004B4B41[0];
    s8 *state = D_0058F660;
    /* The first four entries in this fixed selection state are native halfwords. */
    if (*(s16 *)&D_0058F660[0] == mode
        && (*(s16 *)(state+2)) == D_004B4B59[0]
        && (s16)force_reset == 0)
        return;

    D_00495B6C[0] = 0;
    D_00495B68[0] = 0;
    D_00495B64[0] = 0;
    D_00495B60[0] = 0;
    if (force_reset != 0)
        mode = -1;
    (*(s16 *)(state+0)) = mode;
    (*(s16 *)(state+2)) = force_reset != 0 ? -1 : D_004B4B59[0];
    (*(s16 *)(state+4)) = 0;
    (*(s16 *)(state+6)) = 0;
    state[8] = 0;
    state[9] = 1;
    state[12] = -1;
    state[13] = -1;
    state[14] = 0;
    state[15] = 0;
    state[16] = 3;
    state[17] = 3;

    /* Use the active mode byte of the full runtime context for dispatch. */
    switch (D_004B4B40[1]) {
    case 0:
    case 1:
    case 3:
    case 5:
        state[10] = 0;
        state[11] = -2;
        return;
    case 6:
        switch (D_004B4B59[0]) {
        case 1:
        case 2:
            state[10] = 0;
            state[11] = -2;
            break;
        case 0:
            state[10] = 0;
            state[11] = 1;
            break;
        case 3:
            state[10] = -1;
            state[11] = -1;
            break;
        }
        break;
    default:
        switch (D_004B4B59[0]) {
        case 1:
            state[10] = 0;
            state[11] = -1;
            break;
        case 2:
            state[10] = -1;
            state[11] = 1;
            break;
        case 0:
            state[10] = 0;
            state[11] = 1;
            break;
        case 3:
            state[10] = -1;
            state[11] = -1;
            break;
        }
        break;
    }
}
