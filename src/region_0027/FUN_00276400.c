#include "m2c_prelude.h"

#include "progress_menu_task.h"
typedef struct {
    MenuTask task;
    u8 scheduler_tail[0x10];
    s32 timer;
} MenuTaskStorage;

extern void FUN_0026d570(s32);
extern void FUN_002840b0(s32);
extern s32 audio_routes_all_report_state_0_or_5(s32);
extern void FUN_00276610(MenuTask *);

void FUN_00276400(MenuTask *task)
{
    MenuTaskStorage *storage = (MenuTaskStorage *)task;
    MenuStep step;

    storage->timer = (s32)((u32)storage->timer + 1u);
    if (audio_routes_all_report_state_0_or_5(1) & 5) {
        FUN_0026d570(1);
        FUN_002840b0(0);
        step = FUN_00276610;
        if (FUN_00276610 == 0)
            step = 0;
        task->step.menu = step;
    }
}
