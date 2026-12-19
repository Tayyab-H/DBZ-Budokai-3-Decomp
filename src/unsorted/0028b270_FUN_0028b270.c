#include "m2c_prelude.h"
typedef void (*TaskCallback)();
typedef struct Task { u8 prefix[0x1C]; TaskCallback callback; } Task;
extern void FUN_00288870(s32);
extern void FUN_0028ddf0(void *);
extern void FUN_0028afb0(u8 *);
extern void FUN_0028c580(u8 *);
extern s32 D_004704F8, D_004704FC, D_0047084C;
extern s32 D_00470854, D_00470858, D_00470860;
extern TaskCallback D_00470894;

void FUN_0028b270(Task *task)
{
    s32 result;
    switch (D_004704F8) {
    case 2:
        break;
    case 3:
        D_004704FC = -5;
        break;
    default:
        return;
    }

    result = D_004704FC;
    D_00470860 = 0;
    switch (result) {
    case 0:
    case -1:
    case -2:
        FUN_00288870(D_0047084C + 11);
        task->callback = FUN_0028ddf0 == 0 ? (TaskCallback)0 : FUN_0028ddf0;
        D_00470894 = FUN_0028afb0;
        D_00470854 = 1;
        return;
    case -5:
    default:
        FUN_00288870(4);
        task->callback = FUN_0028ddf0 == 0 ? (TaskCallback)0 : FUN_0028ddf0;
        D_00470858 = 3;
        D_00470894 = FUN_0028c580;
        D_00470854 = 1;
        return;
    }
}
