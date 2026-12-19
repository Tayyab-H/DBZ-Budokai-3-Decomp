#include "chooser_tcb.h"

void FUN_00308bd0(tcb_record *task)
{
    ChooserWork *work = (ChooserWork *)&task->rest[1];
    if (FUN_0030d160(*(u8 **)((u8 *)task + 0x34)) == 4) {
        (work->side + work->scene)[0x11] = 0;
        task->frame_callback = FUN_00308c40 == 0 ? 0 : FUN_00308c40;
    }
}
