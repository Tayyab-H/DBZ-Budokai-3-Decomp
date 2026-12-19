#ifndef DBZ3_TCB_CALLBACK_SLOTS_H
#define DBZ3_TCB_CALLBACK_SLOTS_H

#include <stdint.h>

/*
 * Layout recovered from the 0x5c-byte stride used by 0x00149e50 through
 * 0x0014a6f4 and the script-thread consumers at 0x0014a700..0x0014dc0c.
 * Field names stay neutral where the binary only exposes offsets.
 */
typedef struct TcbCallbackSlot {
    uint32_t slot_number;                 /* +0x00 */
    uint32_t source_record;                /* +0x04 */
    uint32_t source_payload;               /* +0x08 */
    uint32_t active;                       /* +0x0c */
    uint32_t slot_key;                     /* +0x10 */
    uint32_t retire_match_mask;            /* +0x14 */
    uint32_t retire_match_value;           /* +0x18 */
    uint32_t payload_byte_count;           /* +0x1c */
    uint32_t active_thread_count;           /* +0x20; incremented/decremented by script VM */
    uint32_t buffer_24;                    /* +0x24 */
    uint32_t buffer_28;                    /* +0x28 */
    uint32_t buffer_2c;                    /* +0x2c */
    uint32_t buffer_30;                    /* +0x30 */
    uint32_t context_pool;                  /* +0x34; 0x80-byte context records */
    uint32_t row_bytes_38;                 /* +0x38 */
    uint32_t row_bytes_3c;                 /* +0x3c */
    uint32_t row_bytes_40;                 /* +0x40 */
    uint32_t word_44;                      /* +0x44; secondary VM dispatch page table */
    uint32_t word_48;                      /* +0x48; called before resolving a child entry */
    uint32_t word_4c;                      /* +0x4c; called when the final child completes */
    uint32_t word_50;                      /* +0x50; called after creating a child thread */
    uint32_t word_54;                      /* +0x54; called when a child thread completes */
    uint32_t payload_index_bytes;           /* +0x58 */
} TcbCallbackSlot;

/* Build definitions may override the USA image addresses for another layout. */
#ifndef DBZ3_ADDR_TCB_CALLBACK_SLOT_COUNT
#define DBZ3_ADDR_TCB_CALLBACK_SLOT_COUNT 0x004704b8u
#endif
#ifndef DBZ3_ADDR_TCB_CALLBACK_SLOT_POOL_MODE
#define DBZ3_ADDR_TCB_CALLBACK_SLOT_POOL_MODE 0x004704bcu
#endif
#ifndef DBZ3_ADDR_TCB_CALLBACK_BUFFER_0
#define DBZ3_ADDR_TCB_CALLBACK_BUFFER_0 0x004704c0u
#endif
#ifndef DBZ3_ADDR_TCB_CALLBACK_BUFFER_1
#define DBZ3_ADDR_TCB_CALLBACK_BUFFER_1 0x004704c4u
#endif
#ifndef DBZ3_ADDR_TCB_CALLBACK_BUFFER_2
#define DBZ3_ADDR_TCB_CALLBACK_BUFFER_2 0x004704c8u
#endif
#ifndef DBZ3_ADDR_TCB_CALLBACK_BUFFER_3
#define DBZ3_ADDR_TCB_CALLBACK_BUFFER_3 0x004704ccu
#endif
#ifndef DBZ3_ADDR_TCB_CALLBACK_BUFFER_4
#define DBZ3_ADDR_TCB_CALLBACK_BUFFER_4 0x004704d0u
#endif
#ifndef DBZ3_ADDR_TCB_CALLBACK_SLOT_TABLE
#define DBZ3_ADDR_TCB_CALLBACK_SLOT_TABLE 0x004704d4u
#endif

void initialize_tcb_callback_slot_pool(int32_t slot_count,
                                       uint32_t payload_byte_count,
                                       uint32_t buffer_0_bytes,
                                       uint32_t buffer_1_row_bytes,
                                       uint32_t buffer_2_row_bytes,
                                       uint32_t buffer_3_row_bytes,
                                       int32_t use_pool_allocator);
void retire_tcb_records_for_active_callback_slots(void);
void destroy_tcb_callback_slot_pool(void);
int32_t claim_tcb_callback_slot(int32_t slot_key, uint32_t retire_match_mask,
                                uint32_t retire_match_value);
void retire_tcb_records_for_callback_slot(int32_t slot_index);
void set_tcb_callback_slot_source(int32_t slot_index, const void *source);
void set_tcb_callback_slot_word_44(int32_t slot_index, uint32_t value);
void set_tcb_callback_slot_word_48(int32_t slot_index, uint32_t value);
void set_tcb_callback_slot_word_4c(int32_t slot_index, uint32_t value);
void set_tcb_callback_slot_word_50(int32_t slot_index, uint32_t value);
void set_tcb_callback_slot_word_54(int32_t slot_index, uint32_t value);

#endif
