#include "m2c_prelude.h"
typedef void (*TaskCallback)();
typedef struct Task { u8 prefix[0x1C]; TaskCallback callback; } Task;
typedef struct CardPresence { s32 present; u8 reserved[0x3C]; } CardPresence;
extern CardPresence D_00492E44[];
extern const char D_0046B9A0[];
extern u8 D_005AA3C0[];
extern s32 D_004704F8, D_004704FC, D_00470048, D_0047084C;
extern s32 D_00470854, D_00470858, D_00470864, D_00470868;
extern TaskCallback D_00470894;
extern void FUN_00288870(s32);
extern s32 FUN_001a2150(s32, s32, const char *, void *, s32);
extern s32 FUN_001a20d0(s32, s32);
extern void FUN_0028c740(u8 *), FUN_0028cef0(u8 *);
extern void FUN_0028ce10();
extern void FUN_0028d1e0(u8 *), FUN_0028c580(u8 *), FUN_0028ddf0(void *);

void FUN_0028d4d0(Task *task)
{
    s32 slot;
    switch (D_004704F8) {
    case 2:
        break;
    case 3:
        D_004704FC = -5;
        break;
    default:
        return;
    }
    switch (D_004704FC) {
    case 0:
    case -1:
    case -2:
        slot = D_0047084C;
        if (D_00492E44[slot].present != 0) {
            if (FUN_001a2150(slot, 0, D_0046B9A0, D_005AA3C0, 6) != 0)
                goto failure;
            task->callback = FUN_0028c740 == 0 ? (TaskCallback)0 : FUN_0028c740;
        } else {
            switch (D_00470048) {
            case 0:
            case 2:
                if (D_00470864 != 0) {
                    if (FUN_001a20d0(slot, 0) != 0)
                        goto failure;
                    FUN_00288870(12);
                    task->callback = FUN_0028ce10 == 0 ? (TaskCallback)0 : FUN_0028ce10;
                } else {
                    FUN_00288870(6);
                    task->callback = FUN_0028ddf0 == 0 ? (TaskCallback)0 : FUN_0028ddf0;
                    D_00470894 = FUN_0028cef0;
                    D_00470854 = 1;
                }
                break;
            case 5:
            case 4:
                if (D_00470864 != 0) {
                    if (FUN_001a20d0(slot, 0) != 0)
                        goto failure;
                    FUN_00288870(12);
                    task->callback = FUN_0028ce10 == 0 ? (TaskCallback)0 : FUN_0028ce10;
                } else if (D_00470868 != 0) {
                    FUN_00288870(6);
                    task->callback = FUN_0028ddf0 == 0 ? (TaskCallback)0 : FUN_0028ddf0;
                    D_00470894 = FUN_0028cef0;
                    D_00470854 = 1;
                } else {
                    FUN_00288870(23);
                    task->callback = FUN_0028ddf0 == 0 ? (TaskCallback)0 : FUN_0028ddf0;
                    D_00470894 = FUN_0028d1e0;
                    D_00470854 = 1;
                }
                break;
            case 8:
            case 9:
            case 10:
                FUN_00288870(25);
                task->callback = FUN_0028ddf0 == 0 ? (TaskCallback)0 : FUN_0028ddf0;
                D_00470858 = 3;
                D_00470894 = FUN_0028c580;
                break;
            default:
                goto failure;
            }
        }
        return;
    case -5:
    default:
        break;
    }

failure:
    switch (D_00470048) {
    case 0:
    case 2:
    case 4:
    case 5:
    case 8:
    case 9:
    case 10:
        FUN_00288870(4);
        task->callback = FUN_0028ddf0 == 0 ? (TaskCallback)0 : FUN_0028ddf0;
        D_00470858 = 3;
        D_00470894 = FUN_0028c580;
        break;
    }
}
