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

extern void FUN_002f4330(u8 *state);

void FUN_002f4450(tcb_record *context)
{
    FUN_002f4330((u8 *)context->rest[1]);
}
