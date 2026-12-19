#include "chooser_tcb.h"
#include "dialog_tables.h"

extern u16 D_00492FCE[];
extern void FUN_00308af0(void *);

void FUN_00308c40(tcb_record *task)
{
    ChooserWork *work = (ChooserWork *)&task->rest[1];

    if (FUN_0030d140(*(u8 **)((u8 *)task + 0x34)) == 1) {
        ChooserFrame next;
        (work->side + work->scene)[0x11] = 1;
        next = FUN_00308bd0;
        if (next == 0) next = 0;
        else next = FUN_00308bd0;
        task->frame_callback = next;
    } else {
        if (FUN_0030d160(work->transition) != 5) {
            const u8 *input = (const u8 *)D_00492FCE;
            if (*(const u16 *)(input + work->side * 0xB8) & 0x300) {
                work->request = 0;
                D_005C4122[work->side] = 0;
                FUN_0030d300(work->transition);
                {
                    /* Existing scheduler transition to the generic legacy callback. */
                    void (*next)() = FUN_00308af0;
                    if (!next) next = 0;
                    task->frame_callback = next;
                }
            }
        }
    }
}
