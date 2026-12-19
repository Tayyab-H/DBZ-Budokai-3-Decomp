#include <stdint.h>
#include <string.h>
#include "character_shot_control_slot.h"
#include "render_data_context.h"
#include "tcb_scheduler.h"

extern void FUN_001ea300(void);

void reset_character_shot_control_runtime(void)
{
    volatile uint8_t *character;
    volatile uint8_t *render_base = g_render_data_base;
    int32_t character_index;
    retire_tcb_records_by_masks(0x20u, 0x40000020u, 1);
    character_index = 0;
    if (character_index < *(volatile int32_t *)(render_base + 0x88d8))
    {
      character = render_base;
      do {
        volatile uint8_t *shot_base = character + 0x830;
        int32_t slot_group = 0;
        volatile uint8_t *slot_group_base = shot_base;
        do {
            *(volatile int16_t *)(slot_group_base + 0x198) = 0;
            *(volatile uint32_t *)(slot_group_base + 0x190) = 0;
            *(volatile int16_t *)(slot_group_base + 0x1e8) = 0;
            *(volatile uint32_t *)(slot_group_base + 0x1e0) = 0;
            *(volatile int16_t *)(slot_group_base + 0x238) = 0;
            *(volatile uint32_t *)(slot_group_base + 0x230) = 0;
            *(volatile int16_t *)(slot_group_base + 0x288) = 0;
            *(volatile uint32_t *)(slot_group_base + 0x280) = 0;
            *(volatile int16_t *)(slot_group_base + 0x2d8) = 0;
            *(volatile uint32_t *)(slot_group_base + 0x2d0) = 0;
            *(volatile int16_t *)(slot_group_base + 0x328) = 0;
            *(volatile uint32_t *)(slot_group_base + 0x320) = 0;
            *(volatile int16_t *)(slot_group_base + 0x378) = 0;
            *(volatile uint32_t *)(slot_group_base + 0x370) = 0;
            *(volatile int16_t *)(slot_group_base + 0x3c8) = 0;
            *(volatile uint32_t *)(slot_group_base + 0x3c0) = 0;
            slot_group += 8;
            slot_group_base += 0x280;
        } while (slot_group < 16);
        *(volatile uint32_t *)(shot_base + 0x1ae0) = 0;
        memset((void *)(shot_base + 0x1af0), 0, 0x200);
        ++character_index;
        character += 0x2020;
      } while (character_index < *(volatile int32_t *)(render_base + 0x88d8));
    }
    FUN_001ea300();
}
