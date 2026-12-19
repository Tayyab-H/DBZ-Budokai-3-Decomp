#include "m2c_prelude.h"
typedef u8 Tcb;
typedef void (*FrameCallback)(Tcb *);
void FUN_0027ea60(u8 *);
void FUN_0027ec10(void *);
void FUN_00288000(void);
void FUN_0027ddc0(s32);
extern void FUN_0027fca0(Tcb *);
extern f32 D_004703BC;
static inline void set_next(Tcb *task, FrameCallback cb) {
    *(FrameCallback *)((u8 *)task + 0x1C) = cb == 0 ? 0 : cb;
}
void FUN_0027fe10(Tcb *task)
{
    u8 *state = *(u8 **)((u8 *)task + 0x38);
    f32 remaining;
    FUN_0027ea60(state);
    remaining = *(f32 *)(state + 0x40) - D_004703BC;
    *(f32 *)(state + 0x40) = remaining;
    if (remaining <= 0.0f) {
        FUN_00288000();
        FUN_0027ddc0(*(s32 *)(state + 0x00));
        FUN_0027ddc0(*(s32 *)(state + 0x04));
        FUN_0027ec10(state);
        *(f32 *)(state + 0x40) = 60.0f;
        set_next(task, FUN_0027fca0);
    }
}
