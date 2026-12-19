/* Behavior reconstruction of scene-effect callback record groups. */
#include <stdint.h>

#include "callback_record_registry.h"
#include "dynamic_callback_records.h"
#include "lens_flare_callback.h"
#include "scene_effect_callback_groups.h"
#include "scene_effect_template_init.h"
#include "static_callback_record.h"

extern void prepare_dual_context_records(uint32_t selector);

void register_bg_callback_record_for_index(uint32_t index);


void register_bg_callback_records_for_later_context_range(void);


void register_static_callback_records_for_active_context_range(void);


void register_ground_callback_record_for_index(uint32_t index);


void register_ground_callback_records_for_active_context(void);


extern uint32_t D_0044B4C0[];

void dispatch_scene_effect_callback_for_current_row(void)
{
    uint32_t row_index =
        *(uint32_t *)(uintptr_t)DBZ3_ADDR_SCENE_EFFECT_ROW_INDEX;
    uint32_t callback_address = D_0044B4C0[row_index];

    if (callback_address != 0) {
        void (*callback)(void) = (void (*)(void))(uintptr_t)callback_address;
        callback();
    }
}

void initialize_scene_effect_callback_records_for_current_row(void);

