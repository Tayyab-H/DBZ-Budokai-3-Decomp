#ifndef DBZB3_ATR_EFFECT_DISPATCH_H
#define DBZB3_ATR_EFFECT_DISPATCH_H

#include "atr_track_processing.h"
#include "tcb_scheduler.h"

typedef struct AtrEffectCommand {
    AtrTrackRecord *record_00;
    uint32_t record_pointer_04;
    uint32_t record_pointer_08;
    const AtrEffectVector *vector_source_0c;
    const AtrEffectVector *vector_source_10;
    void *owner_context_14;
    tcb_record *tcb_record_18;
    uint8_t unknown_1c_to_1f[4];
    float scale_x_20;
    float scale_y_24;
    float opacity_28;
    uint8_t unknown_2c_to_2f[4];
    uint64_t configuration_word_30;
    uint16_t flags_38;
    uint16_t active_state_3a;
    uint16_t unknown_3c_to_3d;
    int16_t ring_slot_3e;
    uint32_t initialization_count_40;
    uint32_t unknown_44;
    uint32_t parameter_48;
    uint32_t parameter_4c;
    uint64_t configuration_word_50;
    uint32_t unknown_58;
    int16_t initialization_state_5c;
    int16_t auxiliary_result_5e;
} AtrEffectCommand;

typedef struct AtrEffectInstance AtrEffectInstance;

struct AtrEffectInstance {
    uint8_t unknown_00_to_07[8];
    void (*callback_08)(AtrEffectInstance *instance);
    void (*retirement_callback_0c)(AtrEffectInstance *instance);
    uint8_t unknown_10_to_17[8];
    float initial_scale_18;
    uint8_t unknown_1c_to_1f[4];
    AtrEffectCommand command_20;
};

typedef struct AtrEffectTcbRecordLink {
    uint8_t unknown_00_to_2f[0x30];
    AtrEffectCommand *command_pointer_30;
} AtrEffectTcbRecordLink;

extern AtrEffectInstance * volatile g_active_atr_effect_slots[];
extern int8_t g_atr_effect_render_mode;
extern const char g_atr_effect_resource_primary[];
extern const char g_atr_effect_resource_secondary[];
extern const char g_atr_effect_resource_label_primary[];
extern const char g_atr_effect_resource_label_secondary[];
extern void (*g_atr_effect_kind_handlers[])(AtrEffectCommand *command);
extern void (*g_atr_effect_kind_retirement_handlers[])(AtrEffectCommand *command);
extern void (*g_atr_effect_kind_initialization_handlers[])(AtrEffectCommand *command);
extern int32_t (*g_atr_effect_kind_update_handlers[])(AtrEffectCommand *command);
extern volatile uint8_t * volatile g_atr_effect_runtime_config;
extern const uint64_t g_atr_effect_configuration_words[];
/* The three four-entry tables are adjacent in the target's read-only data. */
extern const AtrEffectVector g_atr_kind2_mode_25_first;
extern const AtrEffectVector g_atr_kind2_mode_25_second;
extern const AtrEffectVector g_atr_kind2_mode_8_first;
extern const AtrEffectVector g_atr_kind2_mode_8_second;
extern const AtrEffectVector g_atr_kind2_mode_26_first;
extern const AtrEffectVector g_atr_kind2_mode_26_second;

void dispatch_atr_effect_retirement_handler(AtrEffectInstance *instance);
int32_t update_atr_effect_kind_1(AtrEffectCommand *command);
int32_t update_atr_effect_kind_0(AtrEffectCommand *command);
int32_t update_atr_effect_kind_2(AtrEffectCommand *command);
void transform_atr_effect_reference_vector(AtrEffectVector *output,
                                           const AtrEffectVector *reference,
                                           void *owner_context,
                                           int32_t selector);
int32_t update_atr_effect_kind_3(AtrEffectCommand *command);
int32_t reconcile_atr_effect_context_mask(AtrEffectInstance *instance);
void update_atr_effect_instance(AtrEffectInstance *instance);

void dispatch_atr_effect(AtrTrackRecord *record,
                         const AtrTrackRequest *request);

#endif
