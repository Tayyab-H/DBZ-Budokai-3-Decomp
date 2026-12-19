#include "m2c_prelude.h"
typedef void (*TaskCallback)();
typedef struct Task { u8 prefix[0x1C]; TaskCallback callback; } Task;
extern s32 FUN_001a22f0(s32,s32,s32);
extern void FUN_00288870(s32);
extern const char D_0046BA30[];
extern s32 D_004704F8, D_004704FC, D_0047084C, D_00470858, D_00470898;
extern TaskCallback D_00470894;
extern void FUN_0028bdb0(u8 *), FUN_0028c310(u8 *), FUN_0028c580(u8 *);
extern void FUN_0028ddf0(void *);

void FUN_0028c3e0(Task *task)
{
    switch (D_004704F8) {
    case 2:
        goto check_temp_directory;
    case 3:
        if (D_004704FC == -4)
            goto check_temp_directory;
        FUN_00288870(0x13);
        task->callback = FUN_0028ddf0 == 0 ? (TaskCallback)0 : FUN_0028ddf0;
        D_00470858 = 3;
        D_00470894 = FUN_0028c580;
        return;
    default:
        return;
    }
check_temp_directory:
        if (FUN_001a22f0(D_0047084C, 0, (s32)D_0046BA30) != 0) {
            task->callback = FUN_0028bdb0 == 0 ? (TaskCallback)0 : FUN_0028bdb0;
            D_00470898 = 0;
        } else {
            task->callback = FUN_0028c310 == 0 ? (TaskCallback)0 : FUN_0028c310;
        }
    return;
}
