#ifndef DBZB3_CHARACTER_ANIMATION_CONTEXT_H
#define DBZB3_CHARACTER_ANIMATION_CONTEXT_H

#include <stdint.h>

/* Pointer word at 0x0046FE44. The observed consumer indexes its pointed-to
 * records at a 0x80-byte stride; exact owner and record type remain open. */
extern volatile uint8_t * volatile g_character_runtime_record_base;

void update_character_runtime_record_from_mode_record(const void *record);
void forward_character_mode_record_to_241fa0(const void *record);
void set_character_runtime_record_value_and_complete(const void *record);
void forward_character_mode_record_to_241eb0(const void *record);
void forward_character_mode_record_id_to_241500_selector_2(const void *record);
void forward_character_mode_record_id_to_241500_selector_3(const void *record);
void forward_character_mode_record_halfword_to_215230(const void *record);
void update_character_runtime_record_mode_0x80(const void *record);

#endif
