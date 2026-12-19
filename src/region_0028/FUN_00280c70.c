#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;
typedef void (*TaskStep)(tcb_record *);
typedef struct { u8 bytes[0x64]; } FileRequestSlot;

typedef struct {
    FileRequestSlot *request;
    void *data;
    void *render;
    u8 phase, reserved;
    u16 side;
    s16 portrait;
} BustupState;

typedef struct {
    u8 prefix[0x1C];
    TaskStep update;
    u8 links[0x10];
    BustupState bustup;
} BustupTask;

extern const u32 D_004532F0[40][2];
extern void *queue_file_read_by_id(u32, void *, s32);
extern void release_file_request(FileRequestSlot *, s32);
extern void FUN_00280ab0(tcb_record *);

void FUN_00280c70(tcb_record *task)
{
    BustupTask *owner = (BustupTask *)task;
    BustupState *menu;
    FileRequestSlot *old;
    u16 side;

    if (owner->bustup.portrait == -1) return;
    old = owner->bustup.request;
    side = owner->bustup.side & 1;
    menu = &owner->bustup;
    if (old) release_file_request(old, 0);
    menu->request = queue_file_read_by_id(D_004532F0[menu->portrait][side],0,0);
    owner->update = (FUN_00280ab0 == 0) ? 0 : FUN_00280ab0;
}
