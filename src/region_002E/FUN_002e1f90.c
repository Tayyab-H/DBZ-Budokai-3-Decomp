#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;
struct tcb_record {
    char name[16];
    u32 match_mask, match_value;
    volatile u32 priority;
    void (*frame_callback)(tcb_record *);
    void (*retire_callback)(tcb_record *);
    tcb_record *previous, *next;
    u32 rest[5];
    char payload[1];
};

extern void FUN_001f0810(s32 steps, s32 mode);
extern void FUN_002e1df0(tcb_record *task);
extern s32 query_sofdec_playback_state(s32 slot);
extern void *D_0047093C;
extern u16 D_00492FCE[];
extern u16 D_00493086[];

void FUN_002e1f90(tcb_record *task)
{
    void (*next)(tcb_record *);
    s32 state;

    state = query_sofdec_playback_state(M2C_FIELD(D_0047093C, s32 *, 0xC));
    switch (state) {
    case 1:
        return;
    case 2:
        if (((*D_00492FCE) | (*D_00493086)) & 8) {
        default:
        case 0:
            FUN_001f0810(-1, 0);
            next = FUN_002e1df0;
            if (FUN_002e1df0 == 0)
                next = 0;
            task->frame_callback = next;
        }
        FUN_002e1df0(task);
        return;
    }
}
