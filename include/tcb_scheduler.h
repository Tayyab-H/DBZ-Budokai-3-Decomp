#ifndef DBZ3_TCB_SCHEDULER_H
#define DBZ3_TCB_SCHEDULER_H

#include <stdint.h>

typedef struct tcb_record tcb_record;

/* Shared ADX stop-check task slot at target address 0x00470670. */
extern tcb_record * volatile g_character_audio_stop_check_task_00470670;

char *initialize_tcb_list(uint32_t capacity, uint32_t payload_size);
void run_tcb_list_frame(void);
tcb_record *register_tcb(uint32_t frame_callback, uint32_t retire_callback,
                         uint32_t priority, uint32_t match_mask,
                         uint32_t match_value, const char *name);
void retire_tcb_record(tcb_record *record);
void retire_tcb_records_by_masks(uint32_t match_mask, uint32_t match_value,
                                 int32_t mode);
void retire_tcb_records_by_priority(uint32_t low_priority,
                                    uint32_t high_priority,
                                    uint32_t match_mask);
void set_tcb_context_words(uint32_t context_word_0, uint32_t context_word_1);
void unlink_tcb_record(tcb_record *record);
void clear_bg_cross_fade_state_byte(tcb_record *record);
tcb_record *create_bg_cross_fade_tcb(uint32_t context_word,
                                     uint32_t match_value,
                                     uint32_t match_mask,
                                     float scalar_40,
                                     float scalar_44);

#endif
