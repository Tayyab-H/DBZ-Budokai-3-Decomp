#include "character_animation_context.h"

#include <stdint.h>

extern void FUN_00209530(void *task_record);
extern void FUN_00240f40(uint32_t character_id, int32_t selector);
extern void FUN_00241500(uint32_t character_id, int32_t selector);
extern void *FUN_00241600(uint32_t character_id);
extern void FUN_00215230(int32_t signed_value, int32_t selector);
extern void FUN_00241eb0(uint32_t character_id, int32_t value);
extern void FUN_00241fa0(uint32_t character_id, int32_t value);

void update_character_runtime_record_from_mode_record(const void *record);


void forward_character_mode_record_to_241fa0(const void *record)
{
    const uint8_t *request = (const uint8_t *)record;
    uint32_t character_id = *(const uint32_t *)(const void *)(request + 0x10u);
    int32_t value = *(const int32_t *)(const void *)(request + 0x14u);
    FUN_00241fa0(character_id, value);
}

void set_character_runtime_record_value_and_complete(const void *record);


void forward_character_mode_record_to_241eb0(const void *record)
{
    const uint8_t *request = (const uint8_t *)record;
    uint32_t character_id = *(const uint32_t *)(const void *)(request + 0x10u);
    int32_t value = *(const int32_t *)(const void *)(request + 0x14u);
    FUN_00241eb0(character_id, value);
}

void forward_character_mode_record_id_to_241500_selector_2(const void *record)
{
    const uint8_t *request = (const uint8_t *)record;
    uint32_t character_id = *(const uint32_t *)(const void *)(request + 0x10u);
    FUN_00241500(character_id, 2);
}

void forward_character_mode_record_id_to_241500_selector_3(const void *record)
{
    const uint8_t *request = (const uint8_t *)record;
    uint32_t character_id = *(const uint32_t *)(const void *)(request + 0x10u);
    FUN_00241500(character_id, 3);
}

void forward_character_mode_record_halfword_to_215230(const void *record)
{
    const uint8_t *request = (const uint8_t *)record;
    int16_t value = *(const int16_t *)(const void *)(request + 0x10u);
    FUN_00215230(value, 4);
}
