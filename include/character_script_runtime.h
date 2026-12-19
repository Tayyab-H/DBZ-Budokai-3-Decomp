#ifndef DBZ3_CHARACTER_SCRIPT_RUNTIME_H
#define DBZ3_CHARACTER_SCRIPT_RUNTIME_H

#include <stddef.h>
#include <stdint.h>

/* Observed fields in the character-action context reached through 0x00470570. */
typedef struct CharacterScriptRuntimeContext {
    uint8_t opaque_0000_07e1[0x07e2];
    int16_t script_input_mode_code_07e2; /* +0x07E2 */
    uint8_t opaque_07e4_07f9[0x16];
    int16_t condition_mode_07fa;       /* +0x07FA */
    int16_t selected_condition_value_07fc; /* +0x07FC */
    uint8_t opaque_07fe_88d7[0x80da];
    int32_t character_count_88d8;       /* +0x88D8 */
    uint8_t opaque_88dc_88eb[0x10];
    uint32_t action_pause_gate;       /* +0x88ec */
    float frame_delta;                /* +0x88f0 */
    uint8_t opaque_88f4_88f7[0x04];
    int32_t runtime_mode_code_88f8;   /* +0x88F8 */
    uint8_t opaque_88fc_8907[0x0c];
    float condition_threshold_8908;   /* +0x8908 */
    uint8_t opaque_890c_8933[0x28];
    uint32_t state_by_controller[4];  /* +0x8934 */
    int16_t fade_transition_gate;     /* +0x8944 */
    uint8_t opaque_8946_8949[4];
    int16_t current_controller_index_894a;
    int16_t gate_word_894c;            /* +0x894c */
    volatile int16_t condition_mode_flag_894e; /* +0x894e */
    uint8_t opaque_8950_8976[0x27];
    uint8_t unknown_byte_8977;
    uint8_t opaque_8978_897b[0x04];
    uint8_t condition_event_pending_897c; /* +0x897C */
    uint8_t opaque_897d_8aa7[0x12b];
    uint32_t unknown_runtime_flags_8aa8; /* +0x8AA8 */
    uint8_t opaque_8aac_8ab0[0x05];
    uint8_t condition_auxiliary_flag_8ab1; /* +0x8AB1 */
    uint8_t opaque_8ab2_8ab7[0x06];
    int8_t gate_byte_8ab8;             /* +0x8ab8 */
} CharacterScriptRuntimeContext;

typedef char CharacterScriptRuntimeContext_state_table_offset_check[
    (offsetof(CharacterScriptRuntimeContext, state_by_controller) == 0x8934)
        ? 1 : -1];
typedef char CharacterScriptRuntimeContext_fade_gate_offset_check[
    (offsetof(CharacterScriptRuntimeContext, fade_transition_gate) == 0x8944)
        ? 1 : -1];
typedef char CharacterScriptRuntimeContext_character_count_offset_check[
    (offsetof(CharacterScriptRuntimeContext, character_count_88d8) == 0x88d8)
        ? 1 : -1];
typedef char CharacterScriptRuntimeContext_current_controller_offset_check[
    (offsetof(CharacterScriptRuntimeContext, current_controller_index_894a) == 0x894a)
        ? 1 : -1];
typedef char CharacterScriptRuntimeContext_gate_word_offset_check[
    (offsetof(CharacterScriptRuntimeContext, gate_word_894c) == 0x894c)
        ? 1 : -1];
typedef char CharacterScriptRuntimeContext_condition_flag_offset_check[
    (offsetof(CharacterScriptRuntimeContext, condition_mode_flag_894e) == 0x894e)
        ? 1 : -1];
typedef char CharacterScriptRuntimeContext_gate_byte_offset_check[
    (offsetof(CharacterScriptRuntimeContext, gate_byte_8ab8) == 0x8ab8)
        ? 1 : -1];
typedef char CharacterScriptRuntimeContext_unknown_flags_offset_check[
    (offsetof(CharacterScriptRuntimeContext, unknown_runtime_flags_8aa8) == 0x8aa8)
        ? 1 : -1];
typedef char CharacterScriptRuntimeContext_condition_mode_offset_check[
    (offsetof(CharacterScriptRuntimeContext, condition_mode_07fa) == 0x07fa)
        ? 1 : -1];
typedef char CharacterScriptRuntimeContext_script_input_mode_offset_check[
    (offsetof(CharacterScriptRuntimeContext, script_input_mode_code_07e2) == 0x07e2)
        ? 1 : -1];
typedef char CharacterScriptRuntimeContext_condition_value_offset_check[
    (offsetof(CharacterScriptRuntimeContext, selected_condition_value_07fc) == 0x07fc)
        ? 1 : -1];
typedef char CharacterScriptRuntimeContext_runtime_mode_offset_check[
    (offsetof(CharacterScriptRuntimeContext, runtime_mode_code_88f8) == 0x88f8)
        ? 1 : -1];
typedef char CharacterScriptRuntimeContext_threshold_offset_check[
    (offsetof(CharacterScriptRuntimeContext, condition_threshold_8908) == 0x8908)
        ? 1 : -1];
typedef char CharacterScriptRuntimeContext_condition_pending_offset_check[
    (offsetof(CharacterScriptRuntimeContext, condition_event_pending_897c) == 0x897c)
        ? 1 : -1];
typedef char CharacterScriptRuntimeContext_auxiliary_flag_offset_check[
    (offsetof(CharacterScriptRuntimeContext, condition_auxiliary_flag_8ab1) == 0x8ab1)
        ? 1 : -1];

/* The pointer word at ELF address 0x00470570. Keep it as a linker-resolved
 * symbol for functions whose target accesses it through $gp. */
extern CharacterScriptRuntimeContext *
    g_character_script_runtime_context_pointer_00470570;

#ifndef DBZ3_ADDR_CHARACTER_SCRIPT_RUNTIME_CONTEXT
#define DBZ3_ADDR_CHARACTER_SCRIPT_RUNTIME_CONTEXT 0x00470570u
#endif

#define g_character_script_runtime_context \
    (*(CharacterScriptRuntimeContext **)(uintptr_t) \
        DBZ3_ADDR_CHARACTER_SCRIPT_RUNTIME_CONTEXT)

#endif
