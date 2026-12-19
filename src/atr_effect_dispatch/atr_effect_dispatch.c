#include "atr_effect_dispatch.h"
#include "shared_state_mask_context.h"

#include <stdint.h>

extern AtrEffectInstance *FUN_00215320(int32_t resource_context_key,
                                       int16_t effect_selector);
extern void FUN_002152e0(AtrEffectInstance *instance);
extern void FUN_001258f8(void *destination, int32_t value, uint32_t size);
extern void FUN_0020ccf0(int16_t selector, void *scratch);
extern int16_t FUN_0013c5e0(void *object, void *scratch);
extern void *FUN_00144fc0(const char *resource_name,
                          int32_t unknown_04,
                          uint32_t resource_flags,
                          uint32_t alignment,
                          uint32_t allocation_flags,
                          const char *resource_label);

extern int32_t atr_effect_context_key(const AtrEffectCommand *command);


/* Tail-call adapter installed in the instance's +0x0C retirement callback. */
void dispatch_atr_effect_retirement_handler(AtrEffectInstance *instance)
{
    AtrEffectCommand *command = &instance->command_20;
    int16_t effect_kind = command->record_00->effect_kind_84;

    g_atr_effect_kind_retirement_handlers[effect_kind](command);
}

/* The four kind entries have byte-identical target bodies. */
void retire_atr_effect_kind_0(AtrEffectCommand *command)
{
    volatile SharedStateMaskContext *context =
        g_shared_state_mask_context;
    volatile int16_t *active_effect_count =
        &context->active_effect_count_4d84;
    int16_t count = context->active_effect_count_4d84;

    if (count > 0) {
        *active_effect_count = (int16_t)(count - 1);
        context = g_shared_state_mask_context;
        if (context->active_effect_count_4d84 == 0)
            *((volatile int16_t *)&context->effect_context_mask_4d86) &= INT16_C(0x7fff);
        if (command->tcb_record_18 != 0) {
            retire_tcb_record(command->tcb_record_18);
            command->tcb_record_18 = 0;
        }
    }
    g_active_atr_effect_slots[command->ring_slot_3e] = 0;
}

void retire_atr_effect_kind_1(AtrEffectCommand *command)
{
    volatile SharedStateMaskContext *context =
        g_shared_state_mask_context;
    volatile int16_t *active_effect_count =
        &context->active_effect_count_4d84;
    int16_t count = context->active_effect_count_4d84;

    if (count > 0) {
        *active_effect_count = (int16_t)(count - 1);
        context = g_shared_state_mask_context;
        if (context->active_effect_count_4d84 == 0)
            *((volatile int16_t *)&context->effect_context_mask_4d86) &= INT16_C(0x7fff);
        if (command->tcb_record_18 != 0) {
            retire_tcb_record(command->tcb_record_18);
            command->tcb_record_18 = 0;
        }
    }
    g_active_atr_effect_slots[command->ring_slot_3e] = 0;
}

void retire_atr_effect_kind_2(AtrEffectCommand *command)
{
    volatile SharedStateMaskContext *context =
        g_shared_state_mask_context;
    volatile int16_t *active_effect_count =
        &context->active_effect_count_4d84;
    int16_t count = context->active_effect_count_4d84;

    if (count > 0) {
        *active_effect_count = (int16_t)(count - 1);
        context = g_shared_state_mask_context;
        if (context->active_effect_count_4d84 == 0)
            *((volatile int16_t *)&context->effect_context_mask_4d86) &= INT16_C(0x7fff);
        if (command->tcb_record_18 != 0) {
            retire_tcb_record(command->tcb_record_18);
            command->tcb_record_18 = 0;
        }
    }
    g_active_atr_effect_slots[command->ring_slot_3e] = 0;
}

void retire_atr_effect_kind_3(AtrEffectCommand *command)
{
    volatile SharedStateMaskContext *context =
        g_shared_state_mask_context;
    volatile int16_t *active_effect_count =
        &context->active_effect_count_4d84;
    int16_t count = context->active_effect_count_4d84;

    if (count > 0) {
        *active_effect_count = (int16_t)(count - 1);
        context = g_shared_state_mask_context;
        if (context->active_effect_count_4d84 == 0)
            *((volatile int16_t *)&context->effect_context_mask_4d86) &= INT16_C(0x7fff);
        if (command->tcb_record_18 != 0) {
            retire_tcb_record(command->tcb_record_18);
            command->tcb_record_18 = 0;
        }
    }
    g_active_atr_effect_slots[command->ring_slot_3e] = 0;
}

/* Each kind initializer clears and seeds its own 0xF80-byte ring slot. */
#define DEFINE_ATR_EFFECT_KIND_INITIALIZER(name, copy_second_vector, use_record_scale) \
    void name(AtrEffectCommand *command) \
    { \
        AtrTrackRecord *record = command->record_00; \
        volatile SharedStateMaskContext *context = \
            g_shared_state_mask_context; \
        volatile AtrEffectSlot *slot = \
            &context->atr_effect_slots[command->ring_slot_3e]; \
        uint32_t variant_index; \
        FUN_001258f8((void *)(uintptr_t)slot, 0, UINT32_C(0x0f80)); \
        slot->entries[0].forward_34 = \
            (uint32_t)(uintptr_t)&slot->sentinel_f40; \
        slot->sentinel_f40.backward_38 = (uint32_t)(uintptr_t)slot; \
        slot->entries[0].backward_38 = \
            (uint32_t)(uintptr_t)&slot->sentinel_f00; \
        slot->sentinel_f00.forward_34 = (uint32_t)(uintptr_t)slot; \
        slot->entries[0].vector_00 = *command->vector_source_0c; \
        if (copy_second_vector) \
            slot->entries[0].vector_10 = *command->vector_source_10; \
        if (use_record_scale) { \
            float multiplier; \
            if (g_render_data_base != 0) \
                multiplier = *(volatile float *)(g_render_data_base + \
                                                 UINT32_C(0x88f0)); \
            else if (g_atr_effect_render_mode == 3) \
                multiplier = 1.2f; \
            else \
                multiplier = 1.0f; \
            slot->entries[0].scale_30 = \
                (float)record->effect_scale_5c * multiplier; \
        } else { \
            slot->entries[0].scale_30 = command->scale_y_24; \
        } \
        slot->entries[0].key_index_3c = 0; \
        command->initialization_state_5c = 1; \
        command->initialization_count_40++; \
        command->configuration_word_30 = \
            g_atr_effect_configuration_words[record->effect_configuration_index_78]; \
        variant_index = (uint32_t)record->effect_variant_index_40; \
        if (record->effect_variant_index_40 > 4) { \
            record->effect_variant_index_40 = 4; \
            variant_index = 4; \
        } \
        command->configuration_word_50 = \
            g_atr_effect_configuration_words[variant_index]; \
    }

DEFINE_ATR_EFFECT_KIND_INITIALIZER(initialize_atr_effect_kind_0_slot, 0, 0)
DEFINE_ATR_EFFECT_KIND_INITIALIZER(initialize_atr_effect_kind_1_slot, 0, 1)
DEFINE_ATR_EFFECT_KIND_INITIALIZER(initialize_atr_effect_kind_2_slot, 1, 0)
DEFINE_ATR_EFFECT_KIND_INITIALIZER(initialize_atr_effect_kind_3_slot, 0, 1)

#undef DEFINE_ATR_EFFECT_KIND_INITIALIZER

/* The kind-1 and kind-3 update entries are duplicate frame steppers. */
#define DEFINE_ATR_EFFECT_KIND_UPDATE_HANDLER(name) \
    int32_t name(AtrEffectCommand *command) \
    { \
        AtrTrackRecord *record = command->record_00; \
        volatile SharedStateMaskContext *context = \
            g_shared_state_mask_context; \
        volatile AtrEffectSlot *slot = \
            &context->atr_effect_slots[command->ring_slot_3e]; \
        volatile AtrEffectListNode *first = &slot->sentinel_f00; \
        volatile AtrEffectListNode *tail = &slot->sentinel_f40; \
        volatile AtrEffectKeyframe *entry; \
        uint32_t entry_address; \
        uint32_t next_address; \
        uint32_t previous_address; \
        float multiplier; \
        float previous_scale; \
        float updated_scale; \
        if ((command->flags_38 & UINT16_C(0x8000)) != 0) \
            return 1; \
        entry = &slot->entries[command->initialization_state_5c]; \
        entry_address = (uint32_t)(uintptr_t)entry; \
        if (entry->forward_34 != 0 && \
            entry_address == first->forward_34) { \
            next_address = entry->forward_34; \
            *(volatile uint32_t *)(uintptr_t)(next_address + 0x38) = \
                (uint32_t)(uintptr_t)first; \
            first->forward_34 = \
                *(volatile uint32_t *)(uintptr_t)(next_address + 0x34); \
        } \
        FUN_001258f8((void *)(uintptr_t)entry_address, 0, UINT32_C(0x40)); \
        entry->forward_34 = (uint32_t)(uintptr_t)tail; \
        entry->backward_38 = tail->backward_38; \
        tail->backward_38 = entry_address; \
        previous_address = entry->backward_38; \
        *(volatile uint32_t *)(uintptr_t)(previous_address + 0x34) = \
            entry_address; \
        entry->vector_00 = *command->vector_source_0c; \
        { \
            volatile AtrEffectVector *previous_vector = \
                (volatile AtrEffectVector *)(uintptr_t)previous_address; \
            entry->delta_20.component[0] = \
                entry->vector_00.component[0] - \
                previous_vector->component[0]; \
            entry->delta_20.component[1] = \
                entry->vector_00.component[1] - \
                previous_vector->component[1]; \
            entry->delta_20.component[2] = \
                entry->vector_00.component[2] - \
                previous_vector->component[2]; \
            entry->delta_20.component[3] = \
                entry->vector_00.component[3]; \
        } \
        if (g_render_data_base != 0) \
            multiplier = *(volatile float *)(g_render_data_base + \
                                             UINT32_C(0x88f0)); \
        else if (g_atr_effect_render_mode == 3) \
            multiplier = 1.2f; \
        else \
            multiplier = 1.0f; \
        entry->scale_30 = (float)record->effect_scale_5c * multiplier; \
        entry->key_index_3c = command->initialization_state_5c; \
        command->initialization_state_5c++; \
        command->initialization_count_40++; \
        if (record->effect_scale_5c <= \
            (int32_t)command->initialization_count_40) { \
            command->initialization_count_40 = \
                (uint32_t)record->effect_scale_5c; \
            command->initialization_state_5c = (int16_t) \
                (*(volatile int32_t *)(uintptr_t)(first->forward_34 + 0x3c)); \
        } \
        if (g_render_data_base != 0) \
            multiplier = *(volatile float *)(g_render_data_base + \
                                             UINT32_C(0x88f0)); \
        else if (g_atr_effect_render_mode == 3) \
            multiplier = 1.2f; \
        else \
            multiplier = 1.0f; \
        previous_scale = command->scale_x_20; \
        updated_scale = previous_scale - multiplier; \
        command->scale_x_20 = updated_scale; \
        if (updated_scale < 0.0f) { \
            command->scale_x_20 = 0.0f; \
            command->flags_38 |= UINT16_C(0x8000); \
        } \
        return 0; \
    }

DEFINE_ATR_EFFECT_KIND_UPDATE_HANDLER(update_atr_effect_kind_1)
DEFINE_ATR_EFFECT_KIND_UPDATE_HANDLER(update_atr_effect_kind_3)

#undef DEFINE_ATR_EFFECT_KIND_UPDATE_HANDLER

/* Returns nonzero when the shared mask state retires this effect instance. */
int32_t reconcile_atr_effect_context_mask(AtrEffectInstance *instance);


void update_atr_effect_instance(AtrEffectInstance *instance);


/*
 * Reconstructs the 0x002C9EF0 submission path. Several manager calls and
 * command fields remain address-named in the evidence; their wider APIs have
 * not yet been established.
 */
void dispatch_atr_effect(AtrTrackRecord *record,
                         const AtrTrackRequest *request);

