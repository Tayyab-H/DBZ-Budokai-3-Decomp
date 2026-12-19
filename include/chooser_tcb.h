#ifndef DBZB3_CHOOSER_TCB_H
#define DBZB3_CHOOSER_TCB_H

#include "common.h"

typedef struct tcb_record tcb_record;
typedef void (*ChooserFrame)(tcb_record *);
struct tcb_record {
    char name[16];
    u32 match_mask, match_value;
    volatile u32 priority;
    ChooserFrame frame_callback, retire_callback;
    tcb_record *previous, *next;
    u32 rest[5];
    char payload[1];
};

/* Frame setup zeroes the 0x14-byte region beginning at TCB+0x30.
 * The scene byte pair at +0x11 belongs to the parent, not this child. */
typedef struct {
    u8 *dialog, *transition, *scene;
    u8 reserved_c, side, request, selector, variant, reserved_11[3];
} ChooserWork;
typedef char ChooserWorkSize[sizeof(ChooserWork) == 0x14 ? 1 : -1];

void FUN_00308bd0(tcb_record *);
void FUN_00308c40(tcb_record *);
s16 FUN_0030d140(void *);
s16 FUN_0030d160(void *);
void FUN_0030d300(u8 *);

#endif
