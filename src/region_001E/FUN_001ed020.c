#include "m2c_prelude.h"

/* The runtime task's member at +0x1C has the dispatcher callback ABI. */
typedef void (*ModeCallback)(void *);

extern void initialize_game_mode_runtime(s32 mode);
extern void FUN_0030f0e0(void);
extern void handle_mode_0x06_transition(void *task_context);
extern s32 D_004705F8, D_004705FC, D_00470600, D_00470604;
extern s8 D_004B4B40[], D_004B4BB1[], D_004B4BB2[];

void FUN_001ed020(void *task_context)
{
    s32 initialized;
    s32 previous, next;
    if (D_004B4BB1[0] != 0) {
        initialize_game_mode_runtime(D_004B4BB2[0]);
        initialized = 1;
    } else {
        initialized = 0;
    }
    if (!initialized && D_004705F8 != 0) {
        previous = D_00470600;
        next = D_00470604;
        D_004705F8 = 0;
        D_004705FC = 0;
        D_004B4B40[0] = (s8)previous;
        D_00470600 = next;
        D_00470604 = -1;
        *(ModeCallback *)((u8 *)task_context + 0x1C) = handle_mode_0x06_transition == 0
            ? (ModeCallback)0 : handle_mode_0x06_transition;
        FUN_0030f0e0();
    }
}
