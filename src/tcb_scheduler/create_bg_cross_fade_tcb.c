/*
 * Behavior reconstruction of the main-loop TCB registry at 0x00144CE0..
 * 0x00145484. The sentinel names in the executable are "TCB_Head" and
 * "TCB_Tail". The main loop calls run_tcb_list_frame once per frame.
 *
 * The target is the 32-bit Emotion Engine ABI. Field names describe observed
 * uses; the original meanings of both masks and the global context words are
 * not established. This source has not been compiler-matched.
 */
#include <stdint.h>
#include <string.h>

#include "tcb_scheduler.h"

struct tcb_record {
    char name[0x10];
    uint32_t match_mask;          /* +0x10 */
    uint32_t match_value;         /* +0x14 */
    uint32_t priority;            /* +0x18; list order is ascending */
    int32_t frame_callback;       /* +0x1c; -1 marks an inactive record */
    int32_t retire_callback;      /* +0x20; called by retire_tcb_record */
    tcb_record *previous;         /* +0x24 */
    tcb_record *next;             /* +0x28 */
    uint32_t header_marker;       /* +0x2c */
    uint32_t word_30;             /* +0x30; copied from *(0x00470570)+0x238 */
    uint32_t word_34;             /* +0x34; caller-supplied context word */
    uint32_t word_38;             /* +0x38 */
    uint32_t word_3c;             /* +0x3c */
    uint8_t payload[];            /* +0x40; configured size, rounded to 64 */
};

typedef void (*tcb_callback)(tcb_record *record);

#define TCB_RECORD_COUNT (*(uint32_t *)(uintptr_t)0x00470350u)
#define TCB_ALLOC_INDEX (*(uint32_t *)(uintptr_t)0x00470354u)
#define TCB_FREE_INDEX (*(uint32_t *)(uintptr_t)0x00470358u)
#define TCB_PAYLOAD_SIZE (*(uint32_t *)(uintptr_t)0x0047035cu)
#define TCB_CAPACITY (*(uint32_t *)(uintptr_t)0x00470360u)
#define TCB_RECORD_POOL (*(tcb_record **)(uintptr_t)0x00470364u)
#define TCB_FREE_RING (*(tcb_record ***)(uintptr_t)0x00470368u)
#define TCB_CONTEXT_WORD_0 (*(uint32_t *)(uintptr_t)0x0047036cu)
#define TCB_CONTEXT_WORD_1 (*(uint32_t *)(uintptr_t)0x00470370u)
#define TCB_HEAD ((tcb_record *)(uintptr_t)0x0047e430u)
#define TCB_TAIL ((tcb_record *)(uintptr_t)0x0047e470u)

#define TCB_HEADER_MARKER 0x0d020a0cu
#define TCB_RECORD_STRIDE (TCB_PAYLOAD_SIZE + 0x50u)

extern void *FUN_00124940(int alignment, int size);
extern volatile uint32_t REG_RCNT0_COUNT;

extern tcb_callback callback_at(int32_t address);


char *initialize_tcb_list(uint32_t capacity, uint32_t payload_size);


void run_tcb_list_frame(void);


tcb_record *register_tcb(uint32_t frame_callback, uint32_t retire_callback,
                         uint32_t priority, uint32_t match_mask,
                         uint32_t match_value, const char *name);


void retire_tcb_record(tcb_record *record);


void retire_tcb_records_by_masks(uint32_t match_mask, uint32_t match_value,
                                 int mode);


void retire_tcb_records_by_priority(uint32_t low_priority,
                                    uint32_t high_priority,
                                    uint32_t match_mask);


void set_tcb_context_words(uint32_t context_word_0, uint32_t context_word_1);


void unlink_tcb_record(tcb_record *record);


/*
 * The callback at 0x001F6670 ignores its TCB argument and clears one byte at
 * (*(uint32_t *)0x00470570) + 0x8975. The containing state's purpose is not
 * established; keep the observed address calculation explicit.
 */
void clear_bg_cross_fade_state_byte(tcb_record *record);


/*
 * Register the "BG CROSS FADE" TCB. The first payload words and callback
 * addresses are directly observed; the meanings of word_30 and scalar_40/44
 * remain unresolved.
 */
tcb_record *create_bg_cross_fade_tcb(uint32_t context_word, uint32_t match_value, uint32_t match_mask, float scalar_40, float scalar_44)
{
  tcb_record *record;
  extern char D_00469888[];
  extern char D_001F6690[];
  extern uint32_t D_00470570;
  record = register_tcb((uint32_t) ((uintptr_t) D_001F6690), (uint32_t) ((uintptr_t) clear_bg_cross_fade_state_byte), 0x31ffu, match_mask, match_value, D_00469888);
  record->word_30 = *((uint32_t *) ((uintptr_t) (D_00470570 + 0x238u)));
  record->word_34 = context_word;
  record->word_38 = 0;
  record->word_3c = 0;
  *((float *) (record->payload + 0x00)) = scalar_40;
  *((float *) (record->payload + 0x04)) = scalar_44;
  *((uint32_t *) (record->payload + 0x08)) = 0;
  *((uint32_t *) (record->payload + 0x0c)) = 0;
  return record;
}

