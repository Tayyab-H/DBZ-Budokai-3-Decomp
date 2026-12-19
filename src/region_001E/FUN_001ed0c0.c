#include "m2c_prelude.h"

/* The dispatcher task has a void (*)(void *) member at byte offset 0x1C. */
typedef void (*ModeCallback)(void *);

extern void initialize_game_mode_runtime(s32 mode);
extern void FUN_0029cdb0(void);
extern void FUN_001ed020(void *task);
extern s32 D_004705FC;
extern s8 D_004B4BB0[], D_004B4BB1[], D_004B4BB2[];

void FUN_001ed0c0(void *task)
{
    ModeCallback next;
    s32 initialized;
    if (*D_004B4BB1 != 0) {
        initialize_game_mode_runtime(*D_004B4BB2);
        initialized = 1;
    } else {
        initialized = 0;
    }
    if ((initialized == 0) && (D_004705FC != 0)) {
        next = (FUN_001ed020 == 0)
            ? (ModeCallback)0 : FUN_001ed020;
        {
            s8 *queued = D_004B4BB0;
            s8 queued_value = 1;
            *(ModeCallback *)((u8 *)task + 0x1C) = next;
            *queued = queued_value;
            FUN_0029cdb0();
        }
    }
}
