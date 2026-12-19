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

typedef struct { u8 bytes[0x64]; } FileRequestSlot;

M2C_UNK enqueue_render_graph_record();
void release_file_request(FileRequestSlot *, s32);
M2C_UNK release_pool_block();

void FUN_00280d20(tcb_record *arg0) {
    FileRequestSlot *temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    void *temp_s0;

    temp_s0 = (u8 *)arg0 + 0x30;
    temp_a0 = M2C_FIELD(arg0, FileRequestSlot **, 0x30);
    if (temp_a0 != 0) {
        release_file_request(temp_a0, 0);
    }
    temp_a0_2 = M2C_FIELD(temp_s0, s32 *, 4);
    if (temp_a0_2 != 0) {
        release_pool_block(temp_a0_2);
    }
    temp_a0_3 = M2C_FIELD(temp_s0, s32 *, 8);
    if (temp_a0_3 != 0) {
        enqueue_render_graph_record(temp_a0_3, 1);
    }
}
