#include "m2c_prelude.h"

typedef void (*TaskCallback)(void *);
#include "selection_menu_task.h"
extern void FUN_001f07a0(void);
extern void FUN_002e1a40(TaskCallback);
extern s32 FUN_002e3ed0(void);
extern void FUN_002e3ef0(void);
extern void D_002659E0(void *), D_002659F0(void *);

void FUN_00265a00(SelectionMenuTask *task)
{
    SelectionMenuState *state = task->selection;
    TaskCallback callback;
    FUN_00265800(state);
    switch (FUN_002e3ed0()) {
    case 4:
        FUN_002e1a40(D_002659E0);
        FUN_002e3ef0();
        FUN_001f07a0();
        callback = D_002659F0;
        task->callback.raw = callback == 0 ? 0 : callback;
        break;
    case 5:
        FUN_002e3ef0();
        callback = FUN_00265bf0;
        task->callback.raw = callback == 0 ? 0 : callback;
        FUN_001f07a0();
        break;
    case 3:
        FUN_002e3ef0();
        switch (state->selected) {
        case 0:
            callback = FUN_00265bf0;
            task->callback.raw = callback == 0 ? 0 : callback;
            break;
        case 1:
            callback = FUN_00265bf0;
            task->callback.raw = callback == 0 ? 0 : callback;
            break;
        }
        FUN_001f07a0();
        break;
    }
}
