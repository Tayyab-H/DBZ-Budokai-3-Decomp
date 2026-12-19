#include "script_vm.h"

/* Target opcode-page entries 0x01 and 0x02. */
uint32_t store_script_operand_word(uint32_t *slot_address_field,
                                   ScriptVmContext *context, uint8_t **pc);


uint32_t clear_script_operand_word(uint32_t *slot_address_field,
                                   ScriptVmContext *context, uint8_t **pc);


/* Target opcode-page entries 0x03 and 0x04 use the second operand bank. */
uint32_t store_script_float_operand(uint32_t *slot_address_field,
                                    ScriptVmContext *context, uint8_t **pc);


uint32_t clear_script_float_operand(uint32_t *slot_address_field,
                                    ScriptVmContext *context, uint8_t **pc);


/* Target opcode-page entry 0x05 stores the IEEE-754 value 1.0 in bank 1. */
uint32_t set_script_float_one(uint32_t *slot_address_field,
                              ScriptVmContext *context, uint8_t **pc);


/* Target opcode-page entry 0x06 converts a signed bank-0 word to bank 1. */
uint32_t convert_script_word_to_float(uint32_t *slot_address_field,
                                      ScriptVmContext *context, uint8_t **pc);


/* Target opcode-page entries 0x08 and 0x09 push one word from either bank. */
uint32_t push_script_word_operand(uint32_t *slot_address_field,
                                  ScriptVmContext *context, uint8_t **pc);


uint32_t push_script_float_operand(uint32_t *slot_address_field,
                                   ScriptVmContext *context, uint8_t **pc);


/* Target opcode-page entries 0x0a and 0x0b pop one word into either bank. */
uint32_t pop_script_word_operand(uint32_t *slot_address_field,
                                 ScriptVmContext *context, uint8_t **pc);


uint32_t pop_script_float_operand(uint32_t *slot_address_field,
                                  ScriptVmContext *context, uint8_t **pc);


/* Target opcode-page entries 0x0c and 0x10 increment a bank-0 word. */
uint32_t increment_script_operand_word(uint32_t *slot_address_field, ScriptVmContext *context, uint8_t **pc)
{
  uint32_t destination;
  signed char *bytes;
  int32_t i;
  (void) slot_address_field;
  destination = resolve_script_operand_token(context, pc);
  bytes = (signed char *) ((uintptr_t) destination);
  for (i = 0; i < 4; ++i)
  {
    *bytes = (signed char) (*bytes + 1);
    if (*bytes != 0)
    {
      break;
    }
    bytes++;
  }

  return 1;
}



/*
 * Target opcode-page entries 0x0d and 0x11 decrement only the first byte.
 * The target sign-extends the updated byte with lb, then compares it with
 * positive 0xff; that comparison cannot succeed, so its borrow loop exits.
 */
uint32_t decrement_script_operand_low_byte(uint32_t *slot_address_field,
                                           ScriptVmContext *context,
                                           uint8_t **pc);


extern float read_script_target_float(uint32_t destination);


/* Target opcode-page entries 0x0e and 0x12 add the operand to the target. */
uint32_t add_script_operand_to_target(uint32_t *slot_address_field,
                                      ScriptVmContext *context, uint8_t **pc);


/* Target opcode-page entries 0x0f and 0x13 compute target minus operand. */
uint32_t subtract_script_operand_from_target(uint32_t *slot_address_field,
                                             ScriptVmContext *context,
                                             uint8_t **pc);


/* Target opcode-page entry 0x14 stores the low word of target * operand. */
uint32_t multiply_script_target_by_operand(uint32_t *slot_address_field,
                                           ScriptVmContext *context,
                                           uint8_t **pc);


/* Target opcode-page entry 0x17 stores zero minus the bank-0 target word. */
uint32_t negate_script_target_word(uint32_t *slot_address_field,
                                   ScriptVmContext *context, uint8_t **pc);


/* Target opcode-page entry 0x15 stores signed target / operand. */
uint32_t divide_script_target_by_operand(uint32_t *slot_address_field,
                                         ScriptVmContext *context,
                                         uint8_t **pc);


/* Target opcode-page entry 0x16 stores signed target % operand. */
uint32_t remainder_script_target_by_operand(uint32_t *slot_address_field,
                                            ScriptVmContext *context,
                                            uint8_t **pc);


/* Target dispatch entries (1,0x1c) and (2,0x20) add 1.0 to bank 1. */
uint32_t increment_script_float_target(uint32_t *slot_address_field,
                                       ScriptVmContext *context,
                                       uint8_t **pc);


/* Target dispatch entries (1,0x1d) and (2,0x21) subtract 1.0 from bank 1. */
uint32_t decrement_script_float_target(uint32_t *slot_address_field,
                                       ScriptVmContext *context,
                                       uint8_t **pc);


/* Target dispatch entries (1,0x1e) and (2,0x22) add a bank-1 operand. */
uint32_t add_script_float_operand_to_target(uint32_t *slot_address_field,
                                            ScriptVmContext *context,
                                            uint8_t **pc);


/* Target dispatch entries (1,0x1f) and (2,0x23) subtract source from target. */
uint32_t subtract_script_float_operand_from_target(uint32_t *slot_address_field,
                                                   ScriptVmContext *context,
                                                   uint8_t **pc);


/* Target dispatch entry (2,0x24) multiplies the target by a bank-1 operand. */
uint32_t multiply_script_float_target_by_operand(uint32_t *slot_address_field,
                                                 ScriptVmContext *context,
                                                 uint8_t **pc);


/* Target dispatch entry (2,0x25) divides target by operand, preserving zero. */
uint32_t divide_script_float_target_by_operand(uint32_t *slot_address_field,
                                               ScriptVmContext *context,
                                               uint8_t **pc);


/* Target opcode-page entry 0x26 takes a signed remainder after CVT.W.S. */
uint32_t remainder_script_float_target_by_operand(uint32_t *slot_address_field,
                                                  ScriptVmContext *context,
                                                  uint8_t **pc);


/* Target opcode-page entry 0x27 negates a bank-1 floating-point target. */
uint32_t negate_script_float_target(uint32_t *slot_address_field,
                                    ScriptVmContext *context,
                                    uint8_t **pc);


/* Target opcode-page entry 0x28 computes target^operand with the powf helper. */
uint32_t power_script_float_target_by_operand(uint32_t *slot_address_field,
                                              ScriptVmContext *context,
                                              uint8_t **pc);


/* Target opcode-page entry 0x29 applies the EE SQRT.S operation in place. */
uint32_t sqrt_script_float_target(uint32_t *slot_address_field,
                                  ScriptVmContext *context,
                                  uint8_t **pc);


/* Page-1 opcode 0x18 computes target^operand through the powf-like target. */
uint32_t power_script_target_by_operand(uint32_t *slot_address_field,
                                        ScriptVmContext *context, uint8_t **pc);


/* The target uses one SQRT.S operation; this shim preserves its FPU behavior. */
asm float ee_sqrt_single_instruction(float value);


/* Preserve each target CVT.S.W conversion and the EE's active FCSR mode. */
asm float ee_cvt_single_from_word(int32_t value);


/* Page-2/page-3 bitwise binary handlers operate on bank-0 words. */
uint32_t and_script_target_with_operand(uint32_t *slot_address_field,
                                        ScriptVmContext *context, uint8_t **pc);


uint32_t or_script_target_with_operand(uint32_t *slot_address_field,
                                       ScriptVmContext *context, uint8_t **pc);


uint32_t xor_script_target_with_operand(uint32_t *slot_address_field,
                                        ScriptVmContext *context, uint8_t **pc);


uint32_t complement_script_target_word(uint32_t *slot_address_field,
                                       ScriptVmContext *context, uint8_t **pc);



/* Page-3/page-4 entries 0x34/0x40: sin(16-bit turn angle) to bank 1. */
uint32_t set_script_target_to_sine_of_angle(uint32_t *slot_address_field,
                                            ScriptVmContext *context,
                                            uint8_t **pc);


/* Page-3/page-4 entries 0x35/0x41: cos(16-bit turn angle) to bank 1. */
uint32_t set_script_target_to_cosine_of_angle(uint32_t *slot_address_field,
                                              ScriptVmContext *context,
                                              uint8_t **pc);


/* Page-3/page-4 entries 0x36/0x42: tan(16-bit turn angle) to bank 1. */
uint32_t set_script_target_to_tangent_of_angle(uint32_t *slot_address_field,
                                               ScriptVmContext *context,
                                               uint8_t **pc);


/* Page-3/page-4 entries 0x37/0x43: asin(radians) encoded as a turn word. */
uint32_t set_script_target_to_asin_angle_word(uint32_t *slot_address_field,
                                              ScriptVmContext *context,
                                              uint8_t **pc);


/* Page-3/page-4 entries 0x38/0x44: acos(radians) encoded as a turn word. */
uint32_t set_script_target_to_acos_angle_word(uint32_t *slot_address_field,
                                              ScriptVmContext *context,
                                              uint8_t **pc);


/* Page-3/page-4 entries 0x39/0x45: atan(radians) encoded as a turn word. */
uint32_t set_script_target_to_atan_angle_word(uint32_t *slot_address_field,
                                              ScriptVmContext *context,
                                              uint8_t **pc);


/* Page-3/page-4 entries 0x3a/0x46 store atan2(first, second) in VM word 0. */
uint32_t set_script_atan2_angle_word(uint32_t *slot_address_field,
                                     ScriptVmContext *context, uint8_t **pc);


/* Comparisons publish Boolean all-ones/zero masks in bank-0 word zero. */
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


extern uint32_t load_script_word_at(uint32_t address);


extern void store_script_word_at(uint32_t address, uint32_t value);


extern uint32_t rotate_script_word_by_signed_count(uint32_t value,
                                                   int32_t count,
                                                   int left_on_positive);


/* Opcode bytes 0x4c/0x54/0x60: logical left shift. */
uint32_t shift_script_target_left(uint32_t *slot_address_field,
                                  ScriptVmContext *context, uint8_t **pc);


/* Opcode bytes 0x4d/0x55/0x61: logical right shift. */
uint32_t shift_script_target_right_logical(uint32_t *slot_address_field,
                                           ScriptVmContext *context,
                                           uint8_t **pc);


/* Opcode bytes 0x4e/0x56/0x62: arithmetic right shift. */
uint32_t shift_script_target_right_arithmetic(uint32_t *slot_address_field,
                                              ScriptVmContext *context,
                                              uint8_t **pc);


/* Opcode bytes 0x4f/0x57/0x63 rotate by signed counts in either direction. */
uint32_t rotate_script_target_left(uint32_t *slot_address_field,
                                   ScriptVmContext *context, uint8_t **pc);


/* Opcode bytes 0x58/0x64 rotate opposite to the left-rotation handler. */
uint32_t rotate_script_target_right(uint32_t *slot_address_field,
                                    ScriptVmContext *context, uint8_t **pc);


/* Opcode bytes 0x5c/0x68/0x70: base is bank-0 word 8; add with 32-bit wrap. */
uint32_t jump_script_relative(uint32_t *slot_address_field,
                              ScriptVmContext *context, uint8_t **pc);


/* Opcode bytes 0x5d/0x69/0x71 branch when the first decoded word is nonzero. */
uint32_t jump_script_relative_if_nonzero(uint32_t *slot_address_field,
                                         ScriptVmContext *context,
                                         uint8_t **pc);


/* Opcode bytes 0x5e/0x6a/0x72 branch when the first decoded word is zero. */
uint32_t jump_script_relative_if_zero(uint32_t *slot_address_field,
                                      ScriptVmContext *context, uint8_t **pc);


/* Opcode bytes 0x5f/0x6b/0x73 push the post-operand PC, then branch. */
uint32_t call_script_relative(uint32_t *slot_address_field,
                              ScriptVmContext *context, uint8_t **pc);


/* Opcode bytes 0x6c/0x74 push and branch only for a nonzero condition. */
uint32_t call_script_relative_if_nonzero(uint32_t *slot_address_field,
                                         ScriptVmContext *context,
                                         uint8_t **pc);


/* Opcode bytes 0x6d/0x75 push and branch only for a zero condition. */
uint32_t call_script_relative_if_zero(uint32_t *slot_address_field,
                                      ScriptVmContext *context, uint8_t **pc);


/* Opcode bytes 0x6f/0x77 pop a return PC or restart at the root frame. */
uint32_t return_script_subroutine_or_restart(
    uint32_t *slot_address_field, ScriptVmContext *context, uint8_t **pc);


extern uint32_t script_vm_call_stack_end(uint32_t *slot_address_field,
                                         ScriptVmContext *context);


extern uint32_t pop_script_frame_to_pc(uint32_t *slot_address_field,
                                       ScriptVmContext *context,
                                       uint8_t **pc, uint32_t return_address);


/* Opcode byte 0x78 returns through the call stack when its condition is true. */
uint32_t return_script_if_nonzero(uint32_t *slot_address_field,
                                  ScriptVmContext *context, uint8_t **pc);


/* Opcode byte 0x7a returns through the call stack when its condition is zero. */
uint32_t return_script_if_zero(uint32_t *slot_address_field,
                               ScriptVmContext *context, uint8_t **pc);


/* Opcode byte 0x79 sets PC from operand 2 and pops a frame when condition is true. */
uint32_t jump_script_and_pop_if_nonzero(uint32_t *slot_address_field,
                                        ScriptVmContext *context,
                                        uint8_t **pc);


/* Opcode byte 0x7b sets PC from operand 2 and pops a frame when condition is zero. */
uint32_t jump_script_and_pop_if_zero(uint32_t *slot_address_field,
                                     ScriptVmContext *context, uint8_t **pc);


/* Opcode byte 0x80 returns status 7 with the decoded secondary table index. */
uint32_t dispatch_secondary_script_opcode(uint32_t *slot_address_field,
                                          ScriptVmContext *context,
                                          uint8_t **pc);


/* Opcode bytes 0x7c/0x90 set the saved root-return PC relative to the script base. */
uint32_t set_script_restart_address_from_offset(
    uint32_t *slot_address_field, ScriptVmContext *context, uint8_t **pc);


typedef void (*ScriptChildCreatedCallback)(uint32_t *slot_address_field,
                                           uint32_t context_address);

extern void notify_script_child_created(TcbCallbackSlot *slot,
                                        tcb_record *record,
                                        ScriptVmContext *context);


/* Opcode bytes 0x7d/0x91 use a relative entry and stack word +4 as priority. */
uint32_t spawn_script_child_from_stack_priority(
    uint32_t *slot_address_field, ScriptVmContext *context, uint8_t **pc);


/* Opcode byte 0x98 uses two operands: relative entry offset, then priority. */
uint32_t spawn_script_child_with_priority_operand(
    uint32_t *slot_address_field, ScriptVmContext *context, uint8_t **pc);


/* Opcode bytes 0x7f/0x93 yield with a saturated (operand - 1) frame count. */
uint32_t yield_script_thread_for_countdown(uint32_t *slot_address_field,
                                           ScriptVmContext *context,
                                           uint8_t **pc);


/* Opcode byte 0x96 requests status 5 with entry and priority from the VM stack. */
uint32_t replace_script_thread_from_stack(uint32_t *slot_address_field,
                                          ScriptVmContext *context,
                                          uint8_t **pc);


/* Opcode byte 0x99 requests status 5 with entry offset and priority operands. */
uint32_t replace_script_thread_from_operands(uint32_t *slot_address_field,
                                             ScriptVmContext *context,
                                             uint8_t **pc);


/* Opcode byte 0x07 applies the EE CVT.W.S rounding mode before storing. */
uint32_t convert_script_float_to_word(uint32_t *slot_address_field,
                                      ScriptVmContext *context, uint8_t **pc);


extern uint32_t g_character_script_runtime_context_pointer_00470570;

/* Opcode byte 0x83 stores the audio-route state test in bank-0 word zero. */
uint32_t store_script_route_state_test_result(uint32_t *slot_address_field,
                                              ScriptVmContext *context,
                                              uint8_t **pc);


/* Opcode byte 0x84 yields when the selected route does not report state 3. */
uint32_t yield_script_thread_if_route_state_not_3(
    uint32_t *slot_address_field, ScriptVmContext *context, uint8_t **pc);


/* Opcode byte 0x86 stores the current VM stack word in global 0x00470734. */
uint32_t store_script_stack_word_to_global_00470734(
    uint32_t *slot_address_field, ScriptVmContext *context, uint8_t **pc);


/* Opcode byte 0x85 registers the named global action record. */
uint32_t handle_script_register_global_action(uint32_t *slot_address_field,
                                              ScriptVmContext *context,
                                              uint8_t **pc);

