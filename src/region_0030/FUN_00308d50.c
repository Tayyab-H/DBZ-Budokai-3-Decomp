#include "chooser_tcb.h"

void FUN_00308d50(tcb_record *task)
{
    ChooserFrame next;

    if (FUN_0030d160(*(u8 **)((u8 *)task + 0x34)) >= 4) {
        next = FUN_00308c40;
        if (FUN_00308c40 == 0) {
            next = 0;
        }
        task->frame_callback = next;
    }
}
