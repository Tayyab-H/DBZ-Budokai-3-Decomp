#include "m2c_prelude.h"

typedef struct LoadTask LoadTask;
typedef struct {
    u8 before_descriptor[0xC];
    s32 descriptor;
    u8 before_status[8];
    s32 status;
    u8 before_stage[4];
    s32 stage;
    u8 before_address[4];
    s32 address;
    s32 completion;
} LoadWork;
struct LoadTask {
    u8 head[0x1C];
    void (*callback)(LoadTask *);
    u8 before_work[0x10];
    LoadWork work;
};
extern s32 D_00470830;
extern u8 D_0059CD30[], D_0058F680[];
extern void FUN_0028df20(void);
extern s32 FUN_0028dfc0(s32, s32, s32, s32, s32, s32, s32, void *, s32);
extern void FUN_001f07a0(void);
extern void FUN_002e3a50(LoadTask *);

void FUN_002e37c0(LoadTask *task)
{
    LoadWork *work = &task->work;
    s32 step;
    s32 page;
    s32 offset;
    s32 card_result;
    if (task->work.status == 6) {
        work->status = 2;
    }
    card_result = D_00470830;
    if (card_result == 0) return;
    switch (card_result) {
    case 1: goto advance;
    case 2:
    case 3:
    case -1: break;
    default: goto advance;
    }
        FUN_0028df20();
        work->status = 3;
        goto finish;
advance:
        FUN_0028df20();
        switch (work->stage) {
        case 0:
            FUN_0028dfc0(9, work->descriptor, 1, (s32)((u8 *)work->address + 0xD680), 0, 0, 0, D_0059CD30, 30);
            ++work->stage;
            return;
        case 1:
            work->status = 6;
            /* The first saved profile proceeds directly to its read. */
        case 2:
            step = work->stage;
            page = step - 1;
            offset = page * 0xD680;
            FUN_0028dfc0(page + 9, work->descriptor, page, work->address + offset, 0, 0, 0,
                         D_0058F680 + offset + 0x30, 30);
            ++work->stage;
            return;
        case 3:
            work->stage = -1;
            work->status = 4;
            break;
        default:
            break;
        }
finish:
    FUN_001f07a0();
    FUN_0028df20();
    {
        void (*next)(LoadTask *) = FUN_002e3a50;
        work->completion = 0;
        task->callback = next == 0 ? 0 : next;
    }
}
