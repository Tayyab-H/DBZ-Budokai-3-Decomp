#ifndef DBZ3_SCRIPT_VM_H
#define DBZ3_SCRIPT_VM_H

#include <stdint.h>

#include "tcb_callback_slots.h"
#include "tcb_scheduler.h"

/* Probable shared math-runtime aliases; addresses remain linker-controlled. */
/* Existing powf-like wrapper at 0x0011F6B0 (tail-calls 0x0011CBA0). */
float script_vm_powf_like(float base, float exponent);
/* Target routines: sinf 0x0011F4C0, cosf 0x0011F220, tanf 0x0011F5A8. */
float script_vm_sinf(float radians);
float script_vm_cosf(float radians);
float script_vm_tanf(float radians);
/* Inverse-trig wrappers/cores: acosf 0x0011F650, asinf 0x0011F668. */
float script_vm_acosf(float value);
float script_vm_asinf(float value);
/* Atan targets: atanf 0x0011EE78, atan2f 0x0011F680. */
float script_vm_atanf(float value);
float script_vm_atan2f(float first_operand, float second_operand);

/* Shared wrapper that preserves the EE's active-FCSR CVT.W.S operation. */
int32_t ee_cvt_word_from_float(float value);
float ee_cvt_single_from_word(int32_t value);
float ee_sqrt_single_instruction(float value);
float sqrtf(float value);
float powf(float base, float exponent);
float sinf(float value);
float cosf(float value);
float tanf(float value);
float asinf(float value);
float acosf(float value);
float atanf(float value);
float atan2f(float y, float x);

/* The two operand banks occupy the complete 0x80-byte VM context. */
typedef struct ScriptVmContext {
    uint32_t registers[2][16];
} ScriptVmContext;

/* Fields used by the script callbacks occupy TCB header/payload offsets. */
typedef struct ScriptVmThreadRecord {
    uint8_t opaque_00_2f[0x30];
    uint32_t slot_address;       /* +0x30: TcbCallbackSlot pointer */
    uint32_t context_address;    /* +0x34: ScriptVmContext pointer */
    int16_t countdown;           /* +0x38 */
    int16_t context_index;       /* +0x3a */
    uint32_t callback_3c;        /* +0x3c */
    uint32_t callback_40;        /* +0x40 */
    uint32_t callback_44;        /* +0x44 */
} ScriptVmThreadRecord;

#ifndef DBZ3_ADDR_SCRIPT_OPCODE_ROOT
#define DBZ3_ADDR_SCRIPT_OPCODE_ROOT 0x00400ad0u
#endif
#ifndef DBZ3_ADDR_SCRIPT_VM_PROBE_BASE_GLOBAL
#define DBZ3_ADDR_SCRIPT_VM_PROBE_BASE_GLOBAL 0x00470570u
#endif
#ifndef DBZ3_ADDR_SCRIPT_VM_ACTION_WORD_GLOBAL
#define DBZ3_ADDR_SCRIPT_VM_ACTION_WORD_GLOBAL 0x00470734u
#endif
#ifndef DBZ3_ADDR_SCRIPT_GLOBAL_ACTION_NAME
#define DBZ3_ADDR_SCRIPT_GLOBAL_ACTION_NAME 0x0046f258u
#endif
#ifndef DBZ3_ADDR_SCRIPT_GLOBAL_ACTION_UPDATE
#define DBZ3_ADDR_SCRIPT_GLOBAL_ACTION_UPDATE 0x002ced60u
#endif

void copy_four_script_bytes_forward(void *destination, const void *source);

inline static uint32_t read_script_target_word(const uint8_t *bytes)
{
    uint32_t a0;
    uint32_t v1;
    uint32_t v0;

    a0 = (uint32_t)bytes[0] | ((uint32_t)bytes[1] << 8);
    v1 = (uint32_t)bytes[2] << 16 | a0;
    v0 = (uint32_t)bytes[3] << 24 | v1;
    return v0;
}

inline static float script_vm_turn_word_to_radians(uint32_t angle_word)
{
    float radians;
    asm {
        andi v0, angle_word, 0xffff
        mtc1 v0, f0
        nop
        cvt.s.w f1, f0
        lui v0, 0x40c9
        ori v0, v0, 0xfdb
        mtc1 v0, f0
        nop
        mul.s f1, f0, f1
        lui v0, 0x4780
        mtc1 v0, f0
        nop
        div.s radians, f1, f0
    }
    return radians;
}

inline static uint32_t script_vm_radians_to_turn_word(float radians)
{
    uint32_t turn;
    asm {
        lui v0, 0x4780
        mtc1 v0, f1
        nop
        mul.s f1, f1, radians
        lui v0, 0x40c9
        ori v0, v0, 0xfdb
        mtc1 v0, f0
        nop
        div.s f0, f1, f0
        cvt.w.s f0, f0
        mfc1 v0, f0
        nop
        andi turn, v0, 0xffff
    }
    return turn;
}

inline static void *script_vm_push_slot(ScriptVmContext *context)
{
    void *dest;
    dest = (void *)*(volatile uint32_t *)&context->registers[0][11];
    dest = (void *)((char *)dest - 4);
    *(volatile uint32_t *)&context->registers[0][11] -= 4;
    return dest;
}

uint32_t read_script_operand_word(ScriptVmContext *context, uint8_t **pc);
float read_script_operand_float(ScriptVmContext *context, uint8_t **pc);
uint32_t resolve_script_operand_token(ScriptVmContext *context, uint8_t **pc);
uint32_t resolve_script_operand_token_bank1(ScriptVmContext *context,
                                             uint8_t **pc);
uint32_t store_script_operand_word(uint32_t *slot_address_field,
                                   ScriptVmContext *context, uint8_t **pc);
uint32_t clear_script_operand_word(uint32_t *slot_address_field,
                                   ScriptVmContext *context, uint8_t **pc);
uint32_t store_script_float_operand(uint32_t *slot_address_field,
                                    ScriptVmContext *context, uint8_t **pc);
uint32_t clear_script_float_operand(uint32_t *slot_address_field,
                                    ScriptVmContext *context, uint8_t **pc);
uint32_t set_script_float_one(uint32_t *slot_address_field,
                              ScriptVmContext *context, uint8_t **pc);
uint32_t convert_script_word_to_float(uint32_t *slot_address_field,
                                      ScriptVmContext *context, uint8_t **pc);
uint32_t push_script_word_operand(uint32_t *slot_address_field,
                                 ScriptVmContext *context, uint8_t **pc);
uint32_t push_script_float_operand(uint32_t *slot_address_field,
                                   ScriptVmContext *context, uint8_t **pc);
uint32_t pop_script_word_operand(uint32_t *slot_address_field,
                                 ScriptVmContext *context, uint8_t **pc);
uint32_t pop_script_float_operand(uint32_t *slot_address_field,
                                  ScriptVmContext *context, uint8_t **pc);
uint32_t increment_script_operand_word(uint32_t *slot_address_field,
                                       ScriptVmContext *context, uint8_t **pc);
uint32_t decrement_script_operand_low_byte(uint32_t *slot_address_field,
                                           ScriptVmContext *context,
                                           uint8_t **pc);
uint32_t add_script_operand_to_target(uint32_t *slot_address_field,
                                      ScriptVmContext *context, uint8_t **pc);
uint32_t subtract_script_operand_from_target(uint32_t *slot_address_field,
                                             ScriptVmContext *context,
                                             uint8_t **pc);
uint32_t multiply_script_target_by_operand(uint32_t *slot_address_field,
                                           ScriptVmContext *context,
                                           uint8_t **pc);
uint32_t divide_script_target_by_operand(uint32_t *slot_address_field,
                                         ScriptVmContext *context,
                                         uint8_t **pc);
uint32_t remainder_script_target_by_operand(uint32_t *slot_address_field,
                                            ScriptVmContext *context,
                                            uint8_t **pc);
uint32_t increment_script_float_target(uint32_t *slot_address_field,
                                       ScriptVmContext *context, uint8_t **pc);
uint32_t decrement_script_float_target(uint32_t *slot_address_field,
                                       ScriptVmContext *context, uint8_t **pc);
uint32_t add_script_float_operand_to_target(uint32_t *slot_address_field,
                                            ScriptVmContext *context,
                                            uint8_t **pc);
uint32_t subtract_script_float_operand_from_target(uint32_t *slot_address_field,
                                                   ScriptVmContext *context,
                                                   uint8_t **pc);
uint32_t multiply_script_float_target_by_operand(uint32_t *slot_address_field,
                                                 ScriptVmContext *context,
                                                 uint8_t **pc);
uint32_t divide_script_float_target_by_operand(uint32_t *slot_address_field,
                                               ScriptVmContext *context,
                                               uint8_t **pc);
uint32_t remainder_script_float_target_by_operand(uint32_t *slot_address_field,
                                                  ScriptVmContext *context,
                                                  uint8_t **pc);
uint32_t negate_script_float_target(uint32_t *slot_address_field,
                                    ScriptVmContext *context, uint8_t **pc);
uint32_t power_script_float_target_by_operand(uint32_t *slot_address_field,
                                              ScriptVmContext *context,
                                              uint8_t **pc);
uint32_t sqrt_script_float_target(uint32_t *slot_address_field,
                                  ScriptVmContext *context, uint8_t **pc);
uint32_t power_script_target_by_operand(uint32_t *slot_address_field,
                                        ScriptVmContext *context,
                                        uint8_t **pc);
uint32_t negate_script_target_word(uint32_t *slot_address_field,
                                   ScriptVmContext *context, uint8_t **pc);
uint32_t and_script_target_with_operand(uint32_t *slot_address_field,
                                        ScriptVmContext *context, uint8_t **pc);
uint32_t or_script_target_with_operand(uint32_t *slot_address_field,
                                       ScriptVmContext *context, uint8_t **pc);
uint32_t xor_script_target_with_operand(uint32_t *slot_address_field,
                                        ScriptVmContext *context, uint8_t **pc);
uint32_t complement_script_target_word(uint32_t *slot_address_field,
                                       ScriptVmContext *context, uint8_t **pc);
uint32_t set_script_target_to_sine_of_angle(uint32_t *slot_address_field,
                                            ScriptVmContext *context,
                                            uint8_t **pc);
uint32_t set_script_target_to_cosine_of_angle(uint32_t *slot_address_field,
                                              ScriptVmContext *context,
                                              uint8_t **pc);
uint32_t set_script_target_to_tangent_of_angle(uint32_t *slot_address_field,
                                               ScriptVmContext *context,
                                               uint8_t **pc);
uint32_t set_script_target_to_asin_angle_word(uint32_t *slot_address_field,
                                              ScriptVmContext *context,
                                              uint8_t **pc);
uint32_t set_script_target_to_acos_angle_word(uint32_t *slot_address_field,
                                              ScriptVmContext *context,
                                              uint8_t **pc);
uint32_t set_script_target_to_atan_angle_word(uint32_t *slot_address_field,
                                              ScriptVmContext *context,
                                              uint8_t **pc);
uint32_t set_script_atan2_angle_word(uint32_t *slot_address_field,
                                     ScriptVmContext *context, uint8_t **pc);
uint32_t compare_script_words_greater(uint32_t *slot_address_field,
                                      ScriptVmContext *context, uint8_t **pc);
uint32_t convert_script_word_to_truth_mask(uint32_t *slot_address_field,
                                           ScriptVmContext *context,
                                           uint8_t **pc);
uint32_t compare_script_floats_greater(uint32_t *slot_address_field,
                                       ScriptVmContext *context, uint8_t **pc);
uint32_t convert_script_float_to_truth_mask(uint32_t *slot_address_field,
                                            ScriptVmContext *context,
                                            uint8_t **pc);
uint32_t shift_script_target_left(uint32_t *slot_address_field,
                                  ScriptVmContext *context, uint8_t **pc);
uint32_t shift_script_target_right_logical(uint32_t *slot_address_field,
                                           ScriptVmContext *context,
                                           uint8_t **pc);
uint32_t shift_script_target_right_arithmetic(uint32_t *slot_address_field,
                                              ScriptVmContext *context,
                                              uint8_t **pc);
uint32_t rotate_script_target_left(uint32_t *slot_address_field,
                                   ScriptVmContext *context, uint8_t **pc);
uint32_t rotate_script_target_right(uint32_t *slot_address_field,
                                    ScriptVmContext *context, uint8_t **pc);
uint32_t jump_script_relative(uint32_t *slot_address_field,
                              ScriptVmContext *context, uint8_t **pc);
uint32_t jump_script_relative_if_nonzero(uint32_t *slot_address_field,
                                         ScriptVmContext *context,
                                         uint8_t **pc);
uint32_t jump_script_relative_if_zero(uint32_t *slot_address_field,
                                      ScriptVmContext *context, uint8_t **pc);
uint32_t call_script_relative(uint32_t *slot_address_field,
                              ScriptVmContext *context, uint8_t **pc);
uint32_t call_script_relative_if_nonzero(uint32_t *slot_address_field,
                                         ScriptVmContext *context,
                                         uint8_t **pc);
uint32_t call_script_relative_if_zero(uint32_t *slot_address_field,
                                      ScriptVmContext *context, uint8_t **pc);
uint32_t return_script_subroutine_or_restart(
    uint32_t *slot_address_field, ScriptVmContext *context, uint8_t **pc);
uint32_t return_script_if_nonzero(uint32_t *slot_address_field,
                                  ScriptVmContext *context, uint8_t **pc);
uint32_t return_script_if_zero(uint32_t *slot_address_field,
                               ScriptVmContext *context, uint8_t **pc);
uint32_t jump_script_and_pop_if_nonzero(uint32_t *slot_address_field,
                                        ScriptVmContext *context,
                                        uint8_t **pc);
uint32_t jump_script_and_pop_if_zero(uint32_t *slot_address_field,
                                     ScriptVmContext *context,
                                     uint8_t **pc);
uint32_t dispatch_secondary_script_opcode(uint32_t *slot_address_field,
                                          ScriptVmContext *context,
                                          uint8_t **pc);
uint32_t set_script_restart_address_from_offset(
    uint32_t *slot_address_field, ScriptVmContext *context, uint8_t **pc);
uint32_t spawn_script_child_from_stack_priority(
    uint32_t *slot_address_field, ScriptVmContext *context, uint8_t **pc);
uint32_t spawn_script_child_with_priority_operand(
    uint32_t *slot_address_field, ScriptVmContext *context, uint8_t **pc);
uint32_t yield_script_thread_for_countdown(uint32_t *slot_address_field,
                                           ScriptVmContext *context,
                                           uint8_t **pc);
uint32_t replace_script_thread_from_stack(uint32_t *slot_address_field,
                                          ScriptVmContext *context,
                                          uint8_t **pc);
uint32_t replace_script_thread_from_operands(uint32_t *slot_address_field,
                                             ScriptVmContext *context,
                                             uint8_t **pc);
uint32_t store_script_route_state_test_result(uint32_t *slot_address_field,
                                              ScriptVmContext *context,
                                              uint8_t **pc);
uint32_t yield_script_thread_if_route_state_not_3(
    uint32_t *slot_address_field, ScriptVmContext *context, uint8_t **pc);
uint32_t store_script_stack_word_to_global_00470734(
    uint32_t *slot_address_field, ScriptVmContext *context, uint8_t **pc);
uint32_t handle_script_register_global_action(uint32_t *slot_address_field,
                                              ScriptVmContext *context,
                                              uint8_t **pc);
uint32_t script_audio_route_state_probe(const uint32_t *record_fields);
void store_global_word_00470734(uint32_t value);
void register_script_global_action(void);
void cleanup_script_global_action_context(void *callback_context);

void launch_script_thread_from_callback_slot(int32_t slot_index,
                                              uint32_t entry_index);
void run_script_vm_thread(tcb_record *record);
void complete_script_vm_thread(tcb_record *record);
tcb_record *create_script_vm_thread(TcbCallbackSlot *slot, uint8_t *entry_pc,
                                    uint32_t priority_addend);

#endif
