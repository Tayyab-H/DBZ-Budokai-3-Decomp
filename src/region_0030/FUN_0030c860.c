/* Same value and field types as the accepted 00144EC0 scheduler record.
 * EE stores the callback and work pointer as 32-bit words and invokes that
 * callback as void(tcb_record*). Keep those types at the source boundary.
 */
#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;
struct tcb_record {
    char name[0x10];
    u32 match_mask;
    u32 match_value;
    u32 priority;
    s32 frame_callback;
    s32 retire_callback;
    tcb_record *previous;
    tcb_record *next;
    u32 header_marker;
    u32 word_30;
    u32 word_34;
    u32 word_38;
    u32 word_3c;
    u8 payload[];
};

/* 0030C860 stock is a no-op; accept the scheduler's existing ignored argument. */
void FUN_0030c860(tcb_record *record)
{
    (void)record;
}
