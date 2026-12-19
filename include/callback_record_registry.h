#ifndef DBZ3_CALLBACK_RECORD_REGISTRY_H
#define DBZ3_CALLBACK_RECORD_REGISTRY_H

#include <stdint.h>

#ifndef DBZ3_ADDR_CONTEXT_DESCRIPTOR_ARRAY
#define DBZ3_ADDR_CONTEXT_DESCRIPTOR_ARRAY 0x0051cd14u
#endif
#ifndef DBZ3_ADDR_GLOBAL_CONTEXT_RECORDS
#define DBZ3_ADDR_GLOBAL_CONTEXT_RECORDS 0x0051cd1cu
#endif
#ifndef DBZ3_ADDR_ACTIVE_CONTEXT_INDEX
#define DBZ3_ADDR_ACTIVE_CONTEXT_INDEX 0x0051cd20u
#endif
#ifndef DBZ3_ADDR_SCENE_EFFECT_ROW_BASE
#define DBZ3_ADDR_SCENE_EFFECT_ROW_BASE 0x0044ae50u
#endif
#ifndef DBZ3_ADDR_SCENE_EFFECT_ROW_INDEX
#define DBZ3_ADDR_SCENE_EFFECT_ROW_INDEX 0x0051cce0u
#endif
#ifndef DBZ3_ADDR_CALLBACK_RECORD_SCAN_STATE
#define DBZ3_ADDR_CALLBACK_RECORD_SCAN_STATE 0x0047062cu
#endif
#ifndef DBZ3_ADDR_CALLBACK_RECORD_POOL
#define DBZ3_ADDR_CALLBACK_RECORD_POOL 0x00511770u
#endif
#ifndef DBZ3_ADDR_CALLBACK_RECORD_INDEX_TABLE
#define DBZ3_ADDR_CALLBACK_RECORD_INDEX_TABLE 0x0051c770u
#endif
#ifndef DBZ3_ADDR_CALLBACK_RECORD_LIST_HEAD
#define DBZ3_ADDR_CALLBACK_RECORD_LIST_HEAD 0x0051cb94u
#endif
#ifndef DBZ3_ADDR_CALLBACK_RECORD_LIST_HEADER
#define DBZ3_ADDR_CALLBACK_RECORD_LIST_HEADER 0x0051cb70u
#endif
#ifndef DBZ3_ADDR_CALLBACK_RECORD_LIST_SENTINEL
#define DBZ3_ADDR_CALLBACK_RECORD_LIST_SENTINEL 0x0051cc20u
#endif

/* The target uses 32-bit words for all pointer fields. */
typedef struct CallbackRecord {
    char name[0x10];
    uint32_t word_10;
    uint32_t word_14;
    uint32_t word_18;
    uint32_t priority;
    uint32_t flags;
    uint32_t next_address;     /* +0x24 */
    uint32_t previous_address; /* +0x28 */
    uint32_t word_2c;
    uint8_t payload_30[0x80];
} CallbackRecord;

/* Target entry 0x001f5ef0. A zero selector uses the shared table; any
 * nonzero selector uses the table in the active context descriptor. */
void *get_context_record_by_index(uint32_t active_context_selector,
                                  uint32_t record_index);

/* Target entry 0x001f5fd0. The final three words are preserved as opaque
 * values because their exact source-level types vary across callers. */
CallbackRecord *register_priority_ordered_record(uint32_t priority,
                                                 const char *name,
                                                 uint32_t word_10,
                                                 uint32_t word_14,
                                                 uint32_t word_18);

/* Target entries 0x001f5f50, 0x001f6140, 0x001f62a0, 0x001f6e60,
 * and 0x001f6f10. */
void unregister_callback_record_by_address(uint32_t record_address);
void cleanup_callback_record_registry(void);
void initialize_callback_record_registry(void);
void unregister_callback_record_by_word_10(uint32_t word_10);
void unregister_first_callback_record_with_flag_0x400(void);
void unregister_callback_record_for_context_index(
    uint32_t active_context_selector,
    uint32_t record_index);

/* Target entries 0x001f6330..0x001f65f0 walk the shared priority list and
 * dispatch one of the two opaque callback words under phase-flag predicates. */
void dispatch_record_word_18_unless_both_0x2800_flags_set(void);
void dispatch_record_word_14_when_0x0200_flag_set(void);
void dispatch_record_word_14_when_0x0800_flag_set(void);
void dispatch_record_word_14_when_0x8000_flag_set(void);
void dispatch_record_word_18_when_both_0x2800_flags_set(void);
void dispatch_record_word_14_when_no_0x880f_flags_set(void);

#endif
