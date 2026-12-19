#include "script_vm.h"

/* Target opcode-page entries 0x01 and 0x02. */
uint32_t store_script_operand_word(uint32_t *slot_address_field,
                                   ScriptVmContext *context, uint8_t **pc)
{
    uint32_t value;
    uint32_t destination;

    (void)slot_address_field;
    value = read_script_operand_word(context, pc);
    destination = resolve_script_operand_token(context, pc);
    copy_four_script_bytes_forward((void *)(uintptr_t)destination, &value);
    return 1;
}

uint32_t clear_script_operand_word(uint32_t *slot_address_field,
                                   ScriptVmContext *context, uint8_t **pc)
{
    uint32_t destination;
    uint8_t *bytes;

    (void)slot_address_field;
    destination = resolve_script_operand_token(context, pc);
    bytes = (uint8_t *)(uintptr_t)destination;
    bytes[0] = 0;
    bytes[1] = 0;
    bytes[2] = 0;
    bytes[3] = 0;
    return 1;
}

/* Target opcode-page entries 0x03 and 0x04 use the second operand bank. */
uint32_t store_script_float_operand(uint32_t *slot_address_field,
                                    ScriptVmContext *context, uint8_t **pc)
{
    float value;
    uint32_t destination;

    (void)slot_address_field;
    value = read_script_operand_float(context, pc);
    destination = resolve_script_operand_token_bank1(context, pc);
    copy_four_script_bytes_forward((void *)(uintptr_t)destination, &value);
    return 1;
}

uint32_t clear_script_float_operand(uint32_t *slot_address_field,
                                    ScriptVmContext *context, uint8_t **pc)
{
    uint32_t destination;
    uint8_t *bytes;

    (void)slot_address_field;
    destination = resolve_script_operand_token_bank1(context, pc);
    bytes = (uint8_t *)(uintptr_t)destination;
    bytes[0] = 0;
    bytes[1] = 0;
    bytes[2] = 0;
    bytes[3] = 0;
    return 1;
}

/* Target opcode-page entry 0x05 stores the IEEE-754 value 1.0 in bank 1. */
uint32_t set_script_float_one(uint32_t *slot_address_field,
                              ScriptVmContext *context, uint8_t **pc)
{
    uint32_t destination;
    char *bytes;

    (void)slot_address_field;
    destination = resolve_script_operand_token_bank1(context, pc);
    bytes = (char *)(uintptr_t)destination;
    bytes[0] = 0;
    bytes[1] = 0;
    bytes[2] = (char)0x80;
    bytes[3] = 0x3f;
    return 1;
}

/* Target opcode-page entry 0x06 converts a signed bank-0 word to bank 1. */
uint32_t convert_script_word_to_float(uint32_t *slot_address_field,
                                      ScriptVmContext *context, uint8_t **pc)
{
    uint32_t word;
    float value;
    uint32_t destination;

    (void)slot_address_field;
    word = read_script_operand_word(context, pc);
    value = (float)(int32_t)word;
    destination = resolve_script_operand_token_bank1(context, pc);
    copy_four_script_bytes_forward((void *)(uintptr_t)destination, &value);
    return 1;
}

/* Target opcode-page entries 0x08 and 0x09 push one word from either bank. */
uint32_t push_script_word_operand(uint32_t *slot_address_field,
                                  ScriptVmContext *context, uint8_t **pc)
{
    uint32_t value;

    (void)slot_address_field;
    value = read_script_operand_word(context, pc);
    *(uint32_t *)script_vm_push_slot(context) = value;
    return 1;
}

uint32_t push_script_float_operand(uint32_t *slot_address_field,
                                   ScriptVmContext *context, uint8_t **pc)
{
    float value;

    (void)slot_address_field;
    value = read_script_operand_float(context, pc);
    *(float *)script_vm_push_slot(context) = value;
    return 1;
}

/* Target opcode-page entries 0x0a and 0x0b pop one word into either bank. */
uint32_t pop_script_word_operand(uint32_t *slot_address_field,
                                 ScriptVmContext *context, uint8_t **pc)
{
    uint32_t stack_pointer;
    uint32_t destination;

    (void)slot_address_field;
    stack_pointer = context->registers[0][11];
    destination = resolve_script_operand_token(context, pc);
    copy_four_script_bytes_forward((void *)(uintptr_t)destination,
                                   (const void *)(uintptr_t)stack_pointer);
    context->registers[0][11] += 4u;
    return 1;
}

uint32_t pop_script_float_operand(uint32_t *slot_address_field,
                                  ScriptVmContext *context, uint8_t **pc)
{
    uint32_t stack_pointer;
    uint32_t destination;

    (void)slot_address_field;
    stack_pointer = context->registers[0][11];
    destination = resolve_script_operand_token_bank1(context, pc);
    copy_four_script_bytes_forward((void *)(uintptr_t)destination,
                                   (const void *)(uintptr_t)stack_pointer);
    context->registers[0][11] += 4u;
    return 1;
}

/* Target opcode-page entries 0x0c and 0x10 increment a bank-0 word. */
uint32_t increment_script_operand_word(uint32_t *slot_address_field,
                                       ScriptVmContext *context, uint8_t **pc)
{
    uint32_t destination;
    uint8_t *bytes;
    uint32_t i;

    (void)slot_address_field;
    destination = resolve_script_operand_token(context, pc);
    bytes = (uint8_t *)(uintptr_t)destination;
    for (i = 0; i < 4; ++i) {
        bytes[i] = (uint8_t)(bytes[i] + 1u);
        if (bytes[i] != 0)
            break;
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
                                           uint8_t **pc)
{
    uint32_t destination;
    uint8_t *bytes;

    (void)slot_address_field;
    destination = resolve_script_operand_token(context, pc);
    bytes = (uint8_t *)(uintptr_t)destination;
    bytes[0] = (uint8_t)(bytes[0] - 1u);
    return 1;
}

static float read_script_target_float(uint32_t destination)
{
    union {
        uint32_t bits;
        float value;
    } target;

    target.bits = read_script_target_word((const uint8_t *)(uintptr_t)destination);
    return target.value;
}

/* Target opcode-page entries 0x0e and 0x12 add the operand to the target. */
uint32_t add_script_operand_to_target(uint32_t *slot_address_field,
                                      ScriptVmContext *context, uint8_t **pc)
{
    uint32_t operand;
    uint32_t destination;

    (void)slot_address_field;
    operand = read_script_operand_word(context, pc);
    destination = resolve_script_operand_token(context, pc);
    operand += read_script_target_word((const uint8_t *)(uintptr_t)destination);
    copy_four_script_bytes_forward((void *)(uintptr_t)destination, &operand);
    return 1;
}

/* Target opcode-page entries 0x0f and 0x13 compute target minus operand. */
uint32_t subtract_script_operand_from_target(uint32_t *slot_address_field,
                                             ScriptVmContext *context,
                                             uint8_t **pc)
{
    uint32_t operand;
    uint32_t destination;

    (void)slot_address_field;
    operand = read_script_operand_word(context, pc);
    destination = resolve_script_operand_token(context, pc);
    operand = read_script_target_word((const uint8_t *)(uintptr_t)destination) - operand;
    copy_four_script_bytes_forward((void *)(uintptr_t)destination, &operand);
    return 1;
}

/* Target opcode-page entry 0x14 stores the low word of target * operand. */
uint32_t multiply_script_target_by_operand(uint32_t *slot_address_field,
                                           ScriptVmContext *context,
                                           uint8_t **pc)
{
    uint32_t operand;
    uint32_t destination;

    (void)slot_address_field;
    operand = read_script_operand_word(context, pc);
    destination = resolve_script_operand_token(context, pc);
    operand *= read_script_target_word((const uint8_t *)(uintptr_t)destination);
    copy_four_script_bytes_forward((void *)(uintptr_t)destination, &operand);
    return 1;
}

/* Target opcode-page entry 0x17 stores zero minus the bank-0 target word. */
uint32_t negate_script_target_word(uint32_t *slot_address_field,
                                   ScriptVmContext *context, uint8_t **pc)
{
    uint32_t destination;
    uint32_t value;

    (void)slot_address_field;
    destination = resolve_script_operand_token(context, pc);
    value = read_script_target_word((const uint8_t *)(uintptr_t)destination);
    value = 0u - value;
    copy_four_script_bytes_forward((void *)(uintptr_t)destination, &value);
    return 1;
}

/* Target opcode-page entry 0x15 stores signed target / operand. */
uint32_t divide_script_target_by_operand(uint32_t *slot_address_field,
                                         ScriptVmContext *context,
                                         uint8_t **pc)
{
    uint32_t operand;
    uint32_t destination;

    (void)slot_address_field;
    operand = read_script_operand_word(context, pc);
    destination = resolve_script_operand_token(context, pc);
    if (operand != 0) {
        operand = (uint32_t)((int32_t)read_script_target_word((const uint8_t *)(uintptr_t)destination) / *(const int32_t *)&operand);
    }
    copy_four_script_bytes_forward((void *)(uintptr_t)destination, &operand);
    return 1;
}

/* Target opcode-page entry 0x16 stores signed target % operand. */
uint32_t remainder_script_target_by_operand(uint32_t *slot_address_field,
                                            ScriptVmContext *context,
                                            uint8_t **pc)
{
    uint32_t operand;
    uint32_t destination;

    (void)slot_address_field;
    operand = read_script_operand_word(context, pc);
    destination = resolve_script_operand_token(context, pc);
    if (operand != 0) {
        operand = (uint32_t)((int32_t)read_script_target_word((const uint8_t *)(uintptr_t)destination) % *(const int32_t *)&operand);
    }
    copy_four_script_bytes_forward((void *)(uintptr_t)destination, &operand);
    return 1;
}

/* Target dispatch entries (1,0x1c) and (2,0x20) add 1.0 to bank 1. */
uint32_t increment_script_float_target(uint32_t *slot_address_field, ScriptVmContext *context, uint8_t **pc)
{
  union 
  {
    uint32_t word;
    float value;
  } target;
  float value;
  uint32_t destination;
  (void) slot_address_field;
  destination = resolve_script_operand_token_bank1(context, pc);
  target.word = read_script_target_word((const uint8_t *) destination);
  value = target.value + 1.0f;
  copy_four_script_bytes_forward((void *) destination, &value);
  return 1;
}


/* Target dispatch entries (1,0x1d) and (2,0x21) subtract 1.0 from bank 1. */
uint32_t decrement_script_float_target(uint32_t *slot_address_field, ScriptVmContext *context, uint8_t **pc)
{
  union 
  {
    uint32_t word;
    float value;
  } target;
  float value;
  uint32_t destination;
  (void) slot_address_field;
  destination = resolve_script_operand_token_bank1(context, pc);
  target.word = read_script_target_word((const uint8_t *) destination);
  value = target.value - 1.0f;
  copy_four_script_bytes_forward((void *) destination, &value);
  return 1;
}


/* Target dispatch entries (1,0x1e) and (2,0x22) add a bank-1 operand. */
uint32_t add_script_float_operand_to_target(uint32_t *slot_address_field, ScriptVmContext *context, uint8_t **pc)
{
  uint32_t destination;
  union 
  {
    uint32_t word;
    float value;
  } target;
  float operand;
  (void) slot_address_field;
  operand = read_script_operand_float(context, pc);
  destination = resolve_script_operand_token_bank1(context, pc);
  target.word = read_script_target_word((const uint8_t *) destination);
  operand = operand + target.value;
  copy_four_script_bytes_forward((void *) destination, &operand);
  return 1;
}


/* Target dispatch entries (1,0x1f) and (2,0x23) subtract source from target. */
uint32_t subtract_script_float_operand_from_target(uint32_t *slot_address_field, ScriptVmContext *context, uint8_t **pc)
{
  union 
  {
    uint32_t word;
    float value;
  } target;
  float operand;
  uint32_t destination;
  (void) slot_address_field;
  operand = read_script_operand_float(context, pc);
  destination = resolve_script_operand_token_bank1(context, pc);
  target.word = read_script_target_word((const uint8_t *) destination);
  operand = target.value - operand;
  copy_four_script_bytes_forward((void *) destination, &operand);
  return 1;
}


/* Target dispatch entry (2,0x24) multiplies the target by a bank-1 operand. */
uint32_t multiply_script_float_target_by_operand(uint32_t *slot_address_field, ScriptVmContext *context, uint8_t **pc)
{
  uint32_t destination;
  union 
  {
    uint32_t word;
    float value;
  } target;
  float operand;
  (void) slot_address_field;
  operand = read_script_operand_float(context, pc);
  destination = resolve_script_operand_token_bank1(context, pc);
  target.word = read_script_target_word((const uint8_t *) destination);
  operand = operand * target.value;
  copy_four_script_bytes_forward((void *) destination, &operand);
  return 1;
}


/* Target dispatch entry (2,0x25) divides target by operand, preserving zero. */
uint32_t divide_script_float_target_by_operand(uint32_t *slot_address_field,
                                               ScriptVmContext *context,
                                               uint8_t **pc)
{
    float operand;
    uint32_t destination;
    float value;

    (void)slot_address_field;
    operand = read_script_operand_float(context, pc);
    destination = resolve_script_operand_token_bank1(context, pc);
    value = read_script_target_float(destination);
    if (operand != 0.0f)
        value = value / operand;
    else
        value = operand;
    copy_four_script_bytes_forward((void *)(uintptr_t)destination, &value);
    return 1;
}

/* Target opcode-page entry 0x26 takes a signed remainder after CVT.W.S. */
uint32_t remainder_script_float_target_by_operand(uint32_t *slot_address_field,
                                                  ScriptVmContext *context,
                                                  uint8_t **pc)
{
    float operand;
    uint32_t destination;
    float target;
    float result;
    int32_t target_word;
    int32_t operand_word;
    int32_t remainder;

    (void)slot_address_field;
    operand = read_script_operand_float(context, pc);
    destination = resolve_script_operand_token_bank1(context, pc);
    target = read_script_target_float(destination);

    if (operand == 0.0f) {
        /* The target branches around both conversions and stores this float. */
        result = operand;
    } else {
        target_word = ee_cvt_word_from_float(target);
        operand_word = ee_cvt_word_from_float(operand);

        if ((uint32_t)target_word == 0x80000000u && operand_word == -1) {
            /* EE DIV defines INT32_MIN % -1 as zero without a trap. */
            remainder = 0;
        } else {
            /* If CVT.W.S makes a nonzero operand zero, EE DIV is undefined. */
            remainder = target_word % operand_word;
        }
        result = ee_cvt_single_from_word(remainder);
    }

    copy_four_script_bytes_forward((void *)(uintptr_t)destination, &result);
    return 1;
}

/* Target opcode-page entry 0x27 negates a bank-1 floating-point target. */
uint32_t negate_script_float_target(uint32_t *slot_address_field, ScriptVmContext *context, uint8_t **pc)
{
  union 
  {
    uint32_t word;
    float value;
  } target;
  float value;
  uint32_t destination;
  (void) slot_address_field;
  destination = resolve_script_operand_token_bank1(context, pc);
  target.word = read_script_target_word((const uint8_t *) destination);
  value = -target.value;
  copy_four_script_bytes_forward((void *) destination, &value);
  return 1;
}


/* Target opcode-page entry 0x28 computes target^operand with the powf helper. */
uint32_t power_script_float_target_by_operand(uint32_t *slot_address_field, ScriptVmContext *context, uint8_t **pc)
{
  uint32_t destination;
  union 
  {
    uint32_t word;
    float value;
  } target;
  float operand;
  (void) slot_address_field;
  operand = read_script_operand_float(context, pc);
  destination = resolve_script_operand_token_bank1(context, pc);
  target.word = read_script_target_word((const uint8_t *) destination);
  operand = powf(target.value, operand);
  copy_four_script_bytes_forward((void *) destination, &operand);
  return 1;
}


/* Target opcode-page entry 0x29 applies the EE SQRT.S operation in place. */
uint32_t sqrt_script_float_target(uint32_t *slot_address_field, ScriptVmContext *context, uint8_t **pc)
{
  union 
  {
    uint32_t word;
    float value;
  } target;
  float value;
  uint32_t destination;
  (void) slot_address_field;
  destination = resolve_script_operand_token_bank1(context, pc);
  target.word = read_script_target_word((const uint8_t *) destination);
  value = sqrtf(target.value);
  copy_four_script_bytes_forward((void *) destination, &value);
  return 1;
}


/* Page-1 opcode 0x18 computes target^operand through the powf-like target. */
uint32_t power_script_target_by_operand(uint32_t *slot_address_field,
                                        ScriptVmContext *context, uint8_t **pc)
{
    uint32_t operand;
    uint32_t destination;
    int32_t base_word;
    int32_t exponent_word;
    float base;
    float exponent;
    float result;
    uint32_t result_word;

    (void)slot_address_field;
    operand = read_script_operand_word(context, pc);
    destination = resolve_script_operand_token(context, pc);
    base_word = (int32_t)read_script_target_word(
        (const uint8_t *)(uintptr_t)destination);
    exponent_word = (int32_t)operand;
    base = ee_cvt_single_from_word(base_word);
    exponent = ee_cvt_single_from_word(exponent_word);
    result = script_vm_powf_like(base, exponent);
    result_word = (uint32_t)ee_cvt_word_from_float(result);
    copy_four_script_bytes_forward((void *)(uintptr_t)destination, &result_word);
    return 1;
}

/* The target uses one SQRT.S operation; this shim preserves its FPU behavior. */
asm float ee_sqrt_single_instruction(float value)
{
    .set noreorder
    sqrt.S f0,f12
    jr ra
    nop
    .set reorder
}

/* Preserve each target CVT.S.W conversion and the EE's active FCSR mode. */
asm float ee_cvt_single_from_word(int32_t value)
{
    .set noreorder
    mtc1 a0,f0
    cvt.s.w f0,f0
    jr ra
    nop
    .set reorder
}

/* Page-2/page-3 bitwise binary handlers operate on bank-0 words. */
uint32_t and_script_target_with_operand(uint32_t *slot_address_field,
                                        ScriptVmContext *context, uint8_t **pc)
{
    uint32_t operand;
    uint32_t destination;
    uint32_t value;

    (void)slot_address_field;
    operand = read_script_operand_word(context, pc);
    destination = resolve_script_operand_token(context, pc);
    value = read_script_target_word((const uint8_t *)(uintptr_t)destination);
    value &= operand;
    copy_four_script_bytes_forward((void *)(uintptr_t)destination, &value);
    return 1;
}

uint32_t or_script_target_with_operand(uint32_t *slot_address_field,
                                       ScriptVmContext *context, uint8_t **pc)
{
    uint32_t operand;
    uint32_t destination;
    uint32_t value;

    (void)slot_address_field;
    operand = read_script_operand_word(context, pc);
    destination = resolve_script_operand_token(context, pc);
    value = read_script_target_word((const uint8_t *)(uintptr_t)destination);
    value |= operand;
    copy_four_script_bytes_forward((void *)(uintptr_t)destination, &value);
    return 1;
}

uint32_t xor_script_target_with_operand(uint32_t *slot_address_field,
                                        ScriptVmContext *context, uint8_t **pc)
{
    uint32_t operand;
    uint32_t destination;
    uint32_t value;

    (void)slot_address_field;
    operand = read_script_operand_word(context, pc);
    destination = resolve_script_operand_token(context, pc);
    value = read_script_target_word((const uint8_t *)(uintptr_t)destination);
    value ^= operand;
    copy_four_script_bytes_forward((void *)(uintptr_t)destination, &value);
    return 1;
}

uint32_t complement_script_target_word(uint32_t *slot_address_field,
                                       ScriptVmContext *context, uint8_t **pc)
{
    uint32_t destination;
    uint32_t value;

    (void)slot_address_field;
    destination = resolve_script_operand_token(context, pc);
    value = read_script_target_word((const uint8_t *)(uintptr_t)destination);
    value = ~*(const uint32_t *)&value;
    copy_four_script_bytes_forward((void *)(uintptr_t)destination, &value);
    return 1;
}


/* Page-3/page-4 entries 0x34/0x40: sin(16-bit turn angle) to bank 1. */
uint32_t set_script_target_to_sine_of_angle(uint32_t *slot_address_field,
                                            ScriptVmContext *context,
                                            uint8_t **pc)
{
    uint32_t destination;
    uint32_t angle_word;
    float radians;
    float result;

    (void)slot_address_field;
    angle_word = read_script_operand_word(context, pc);
    destination = resolve_script_operand_token_bank1(context, pc);
    radians = script_vm_turn_word_to_radians(angle_word);
    result = sinf(radians);
    copy_four_script_bytes_forward((void *)(destination), &result);
    return 1;
}

/* Page-3/page-4 entries 0x35/0x41: cos(16-bit turn angle) to bank 1. */
uint32_t set_script_target_to_cosine_of_angle(uint32_t *slot_address_field,
                                              ScriptVmContext *context,
                                              uint8_t **pc)
{
    uint32_t destination;
    uint32_t angle_word;
    float radians;
    float result;

    (void)slot_address_field;
    angle_word = read_script_operand_word(context, pc);
    destination = resolve_script_operand_token_bank1(context, pc);
    radians = script_vm_turn_word_to_radians(angle_word);
    result = cosf(radians);
    copy_four_script_bytes_forward((void *)(destination), &result);
    return 1;
}

/* Page-3/page-4 entries 0x36/0x42: tan(16-bit turn angle) to bank 1. */
uint32_t set_script_target_to_tangent_of_angle(uint32_t *slot_address_field,
                                               ScriptVmContext *context,
                                               uint8_t **pc)
{
    uint32_t destination;
    uint32_t angle_word;
    float radians;
    float result;

    (void)slot_address_field;
    angle_word = read_script_operand_word(context, pc);
    destination = resolve_script_operand_token_bank1(context, pc);
    radians = script_vm_turn_word_to_radians(angle_word);
    result = tanf(radians);
    copy_four_script_bytes_forward((void *)(destination), &result);
    return 1;
}

/* Page-3/page-4 entries 0x37/0x43: asin(radians) encoded as a turn word. */
uint32_t set_script_target_to_asin_angle_word(uint32_t *slot_address_field,
                                              ScriptVmContext *context,
                                              uint8_t **pc)
{
    float operand;
    uint32_t destination;
    uint32_t turn_word;

    (void)slot_address_field;
    operand = read_script_operand_float(context, pc);
    destination = resolve_script_operand_token(context, pc);
    turn_word = script_vm_radians_to_turn_word(asinf(operand));
    copy_four_script_bytes_forward((void *)(destination), &turn_word);
    return 1;
}

/* Page-3/page-4 entries 0x38/0x44: acos(radians) encoded as a turn word. */
uint32_t set_script_target_to_acos_angle_word(uint32_t *slot_address_field,
                                              ScriptVmContext *context,
                                              uint8_t **pc)
{
    float operand;
    uint32_t destination;
    uint32_t turn_word;

    (void)slot_address_field;
    operand = read_script_operand_float(context, pc);
    destination = resolve_script_operand_token(context, pc);
    turn_word = script_vm_radians_to_turn_word(acosf(operand));
    copy_four_script_bytes_forward((void *)(destination), &turn_word);
    return 1;
}

/* Page-3/page-4 entries 0x39/0x45: atan(radians) encoded as a turn word. */
uint32_t set_script_target_to_atan_angle_word(uint32_t *slot_address_field,
                                              ScriptVmContext *context,
                                              uint8_t **pc)
{
    float operand;
    uint32_t destination;
    uint32_t turn_word;

    (void)slot_address_field;
    operand = read_script_operand_float(context, pc);
    destination = resolve_script_operand_token(context, pc);
    turn_word = script_vm_radians_to_turn_word(atanf(operand));
    copy_four_script_bytes_forward((void *)(destination), &turn_word);
    return 1;
}

/* Page-3/page-4 entries 0x3a/0x46 store atan2(first, second) in VM word 0. */
uint32_t set_script_atan2_angle_word(uint32_t *slot_address_field,
                                     ScriptVmContext *context, uint8_t **pc)
{
    float first_operand;
    float second_operand;
    float radians;

    (void)slot_address_field;
    first_operand = read_script_operand_float(context, pc);
    second_operand = read_script_operand_float(context, pc);
    radians = atan2f(first_operand, second_operand);
    context->registers[0][0] = script_vm_radians_to_turn_word(radians);
    return 1;
}

/* Comparisons publish Boolean all-ones/zero masks in bank-0 word zero. */
uint32_t compare_script_words_greater(uint32_t *slot_address_field,
                                      ScriptVmContext *context, uint8_t **pc)
{
    int32_t first_operand;
    int32_t second_operand;

    (void)slot_address_field;
    first_operand = (int32_t)read_script_operand_word(context, pc);
    second_operand = (int32_t)read_script_operand_word(context, pc);
    first_operand = -(int32_t)(second_operand < first_operand);
    context->registers[0][0] = (uint32_t)first_operand;
    return 1;
}

uint32_t convert_script_word_to_truth_mask(uint32_t *slot_address_field,
                                           ScriptVmContext *context,
                                           uint8_t **pc)
{
    uint32_t value;

    (void)slot_address_field;
    value = read_script_operand_word(context, pc);
    context->registers[0][0] = -(uint32_t)(value != 0);
    return 1;
}

uint32_t compare_script_floats_greater(uint32_t *slot_address_field,
                                       ScriptVmContext *context, uint8_t **pc)
{
    float first_operand;
    float second_operand;

    (void)slot_address_field;
    first_operand = read_script_operand_float(context, pc);
    second_operand = read_script_operand_float(context, pc);
    context->registers[0][0] = -(uint32_t)(second_operand < first_operand);
    return 1;
}

uint32_t convert_script_float_to_truth_mask(uint32_t *slot_address_field,
                                            ScriptVmContext *context,
                                            uint8_t **pc)
{
    float operand;

    (void)slot_address_field;
    operand = read_script_operand_float(context, pc);
    context->registers[0][0] = -(uint32_t)(operand != 0.0f);
    return 1;
}

static uint32_t load_script_word_at(uint32_t address)
{
    const uint8_t *bytes;

    bytes = (const uint8_t *)(uintptr_t)address;
    return (uint32_t)bytes[0] |
           ((uint32_t)bytes[1] << 8) |
           ((uint32_t)bytes[2] << 16) |
           ((uint32_t)bytes[3] << 24);
}

static void store_script_word_at(uint32_t address, uint32_t value)
{
    copy_four_script_bytes_forward((void *)(uintptr_t)address, &value);
}

static uint32_t rotate_script_word_by_signed_count(uint32_t value,
                                                   int32_t count,
                                                   int left_on_positive)
{
    if ((count > 0 && left_on_positive != 0) ||
        (count < 0 && left_on_positive == 0)) {
        do {
            value = (value << 1) | (value >> 31);
            count -= 1;
        } while (count > 0);
    } else if (count != 0) {
        do {
            value = (value >> 1) | (value << 31);
            count += 1;
        } while (count < 0);
    }
    return value;
}

/* Opcode bytes 0x4c/0x54/0x60: logical left shift. */
uint32_t shift_script_target_left(uint32_t *slot_address_field,
                                  ScriptVmContext *context, uint8_t **pc)
{
    uint32_t operand;
    uint32_t destination;
    uint32_t value;

    (void)slot_address_field;
    operand = read_script_operand_word(context, pc);
    destination = resolve_script_operand_token(context, pc);
    value = read_script_target_word((const uint8_t *)(uintptr_t)destination);
    value = *(const uint32_t *)&value << operand;
    copy_four_script_bytes_forward((void *)(uintptr_t)destination, &value);
    return 1;
}

/* Opcode bytes 0x4d/0x55/0x61: logical right shift. */
uint32_t shift_script_target_right_logical(uint32_t *slot_address_field,
                                           ScriptVmContext *context,
                                           uint8_t **pc)
{
    uint32_t operand;
    uint32_t destination;
    uint32_t value;

    (void)slot_address_field;
    operand = read_script_operand_word(context, pc);
    destination = resolve_script_operand_token(context, pc);
    value = read_script_target_word((const uint8_t *)(uintptr_t)destination);
    value = *(const uint32_t *)&value >> operand;
    copy_four_script_bytes_forward((void *)(uintptr_t)destination, &value);
    return 1;
}

/* Opcode bytes 0x4e/0x56/0x62: arithmetic right shift. */
uint32_t shift_script_target_right_arithmetic(uint32_t *slot_address_field,
                                              ScriptVmContext *context,
                                              uint8_t **pc)
{
    uint32_t operand;
    uint32_t destination;
    uint32_t value;

    (void)slot_address_field;
    operand = read_script_operand_word(context, pc);
    destination = resolve_script_operand_token(context, pc);
    value = read_script_target_word((const uint8_t *)(uintptr_t)destination);
    value = (uint32_t)(*(const int32_t *)&value >> operand);
    copy_four_script_bytes_forward((void *)(uintptr_t)destination, &value);
    return 1;
}

/* Opcode bytes 0x4f/0x57/0x63 rotate by signed counts in either direction. */
uint32_t rotate_script_target_left(uint32_t *slot_address_field,
                                   ScriptVmContext *context, uint8_t **pc)
{
    int32_t count;
    uint32_t destination;
    uint32_t value;

    (void)slot_address_field;
    count = (int32_t)read_script_operand_word(context, pc);
    destination = resolve_script_operand_token(context, pc);
    value = load_script_word_at(destination);
    value = rotate_script_word_by_signed_count(value, count, 1);
    store_script_word_at(destination, value);
    return 1;
}

/* Opcode bytes 0x58/0x64 rotate opposite to the left-rotation handler. */
uint32_t rotate_script_target_right(uint32_t *slot_address_field,
                                    ScriptVmContext *context, uint8_t **pc)
{
    int32_t count;
    uint32_t destination;
    uint32_t value;

    (void)slot_address_field;
    count = (int32_t)read_script_operand_word(context, pc);
    destination = resolve_script_operand_token(context, pc);
    value = load_script_word_at(destination);
    value = rotate_script_word_by_signed_count(value, count, 0);
    store_script_word_at(destination, value);
    return 1;
}

/* Opcode bytes 0x5c/0x68/0x70: base is bank-0 word 8; add with 32-bit wrap. */
uint32_t jump_script_relative(uint32_t *slot_address_field,
                              ScriptVmContext *context, uint8_t **pc)
{
    uint32_t offset;

    (void)slot_address_field;
    offset = read_script_operand_word(context, pc);
    *pc = (uint8_t *)(uintptr_t)(context->registers[0][8] + offset);
    return 1;
}

/* Opcode bytes 0x5d/0x69/0x71 branch when the first decoded word is nonzero. */
uint32_t jump_script_relative_if_nonzero(uint32_t *slot_address_field,
                                         ScriptVmContext *context,
                                         uint8_t **pc)
{
    uint32_t condition;
    uint32_t offset;

    (void)slot_address_field;
    condition = read_script_operand_word(context, pc);
    offset = read_script_operand_word(context, pc);
    if (condition != 0) {
        *pc = (uint8_t *)(uintptr_t)(context->registers[0][8] + offset);
    }
    return 1;
}

/* Opcode bytes 0x5e/0x6a/0x72 branch when the first decoded word is zero. */
uint32_t jump_script_relative_if_zero(uint32_t *slot_address_field,
                                      ScriptVmContext *context, uint8_t **pc)
{
    uint32_t condition;
    uint32_t offset;

    (void)slot_address_field;
    condition = read_script_operand_word(context, pc);
    offset = read_script_operand_word(context, pc);
    if (condition == 0) {
        *pc = (uint8_t *)(uintptr_t)(context->registers[0][8] + offset);
    }
    return 1;
}

/* Opcode bytes 0x5f/0x6b/0x73 push the post-operand PC, then branch. */
uint32_t call_script_relative(uint32_t *slot_address_field,
                              ScriptVmContext *context, uint8_t **pc)
{
    uint32_t offset;

    (void)slot_address_field;
    offset = read_script_operand_word(context, pc);
    context->registers[0][11] -= 4u;
    *(uint32_t *)(uintptr_t)context->registers[0][11] = (uint32_t)(uintptr_t)*pc;
    *pc = (uint8_t *)(uintptr_t)(context->registers[0][8] + offset);
    return 1;
}

/* Opcode bytes 0x6c/0x74 push and branch only for a nonzero condition. */
uint32_t call_script_relative_if_nonzero(uint32_t *slot_address_field,
                                         ScriptVmContext *context,
                                         uint8_t **pc)
{
    uint32_t condition;
    uint32_t offset;

    (void)slot_address_field;
    condition = read_script_operand_word(context, pc);
    offset = read_script_operand_word(context, pc);
    if (condition != 0) {
        context->registers[0][11] -= 4u;
        *(uint32_t *)(uintptr_t)context->registers[0][11] = (uint32_t)(uintptr_t)*pc;
        *pc = (uint8_t *)(uintptr_t)(context->registers[0][8] + offset);
    }
    return 1;
}

/* Opcode bytes 0x6d/0x75 push and branch only for a zero condition. */
uint32_t call_script_relative_if_zero(uint32_t *slot_address_field,
                                      ScriptVmContext *context, uint8_t **pc)
{
    uint32_t condition;
    uint32_t offset;

    (void)slot_address_field;
    condition = read_script_operand_word(context, pc);
    offset = read_script_operand_word(context, pc);
    if (condition == 0) {
        context->registers[0][11] -= 4u;
        *(uint32_t *)(uintptr_t)context->registers[0][11] = (uint32_t)(uintptr_t)*pc;
        *pc = (uint8_t *)(uintptr_t)(context->registers[0][8] + offset);
    }
    return 1;
}

/* Opcode bytes 0x6f/0x77 pop a return PC or restart at the root frame. */
uint32_t return_script_subroutine_or_restart(
    uint32_t *slot_address_field, ScriptVmContext *context, uint8_t **pc)
{
    TcbCallbackSlot *slot;
    uint32_t return_address;
    uint32_t stack_end;

    return_address = read_script_operand_word(context, pc);
    slot = (TcbCallbackSlot *)(uintptr_t)*slot_address_field;
    stack_end = context->registers[0][15] + slot->row_bytes_40;
    if (context->registers[0][11] >= stack_end) {
        return 2;
    }

    *pc = (uint8_t *)(uintptr_t)return_address;
    context->registers[0][11] += 4u;
    return 1;
}

static uint32_t script_vm_call_stack_end(uint32_t *slot_address_field,
                                         ScriptVmContext *context)
{
    TcbCallbackSlot *slot;

    slot = (TcbCallbackSlot *)(uintptr_t)*slot_address_field;
    return context->registers[0][15] + slot->row_bytes_40;
}

static uint32_t pop_script_frame_to_pc(uint32_t *slot_address_field,
                                       ScriptVmContext *context,
                                       uint8_t **pc, uint32_t return_address)
{
    uint32_t stack_pointer;

    stack_pointer = context->registers[0][11];
    if (stack_pointer >= script_vm_call_stack_end(slot_address_field,
                                                  context)) {
        return 2;
    }
    *pc = (uint8_t *)(uintptr_t)return_address;
    context->registers[0][11] = stack_pointer + 4u;
    return 1;
}

/* Opcode byte 0x78 returns through the call stack when its condition is true. */
uint32_t return_script_if_nonzero(uint32_t *slot_address_field,
                                  ScriptVmContext *context, uint8_t **pc)
{
    uint32_t condition;
    uint32_t stack_pointer;
    uint32_t return_address;

    condition = read_script_operand_word(context, pc);
    if (condition == 0) {
        return 1;
    }
    stack_pointer = context->registers[0][11];
    if (stack_pointer >= script_vm_call_stack_end(slot_address_field,
                                                  context)) {
        return 2;
    }
    return_address = load_script_word_at(stack_pointer);
    *pc = (uint8_t *)(uintptr_t)return_address;
    context->registers[0][11] = stack_pointer + 4u;
    return 1;
}

/* Opcode byte 0x7a returns through the call stack when its condition is zero. */
uint32_t return_script_if_zero(uint32_t *slot_address_field,
                               ScriptVmContext *context, uint8_t **pc)
{
    uint32_t condition;
    uint32_t stack_pointer;
    uint32_t return_address;

    condition = read_script_operand_word(context, pc);
    if (condition != 0) {
        return 1;
    }
    stack_pointer = context->registers[0][11];
    if (stack_pointer >= script_vm_call_stack_end(slot_address_field,
                                                  context)) {
        return 2;
    }
    return_address = load_script_word_at(stack_pointer);
    *pc = (uint8_t *)(uintptr_t)return_address;
    context->registers[0][11] = stack_pointer + 4u;
    return 1;
}

/* Opcode byte 0x79 sets PC from operand 2 and pops a frame when condition is true. */
uint32_t jump_script_and_pop_if_nonzero(uint32_t *slot_address_field,
                                        ScriptVmContext *context,
                                        uint8_t **pc)
{
    uint32_t condition;
    uint32_t destination;

    condition = read_script_operand_word(context, pc);
    destination = read_script_operand_word(context, pc);
    if (condition != 0) {
        return pop_script_frame_to_pc(slot_address_field, context, pc,
                                      destination);
    }
    return 1;
}

/* Opcode byte 0x7b sets PC from operand 2 and pops a frame when condition is zero. */
uint32_t jump_script_and_pop_if_zero(uint32_t *slot_address_field,
                                     ScriptVmContext *context, uint8_t **pc)
{
    uint32_t condition;
    uint32_t destination;

    condition = read_script_operand_word(context, pc);
    destination = read_script_operand_word(context, pc);
    if (condition == 0) {
        return pop_script_frame_to_pc(slot_address_field, context, pc,
                                      destination);
    }
    return 1;
}

/* Opcode byte 0x80 returns status 7 with the decoded secondary table index. */
uint32_t dispatch_secondary_script_opcode(uint32_t *slot_address_field,
                                          ScriptVmContext *context,
                                          uint8_t **pc)
{
    uint32_t encoded_index;

    (void)slot_address_field;
    encoded_index = read_script_operand_word(context, pc);
    return (encoded_index << 8) + 7u;
}

/* Opcode bytes 0x7c/0x90 set the saved root-return PC relative to the script base. */
uint32_t set_script_restart_address_from_offset(
    uint32_t *slot_address_field, ScriptVmContext *context, uint8_t **pc)
{
    uint32_t offset;

    (void)slot_address_field;
    offset = read_script_operand_word(context, pc);
    context->registers[0][10] = context->registers[0][8] + offset;
    return 1;
}

typedef void (*ScriptChildCreatedCallback)(uint32_t *slot_address_field,
                                           uint32_t context_address);

static void notify_script_child_created(TcbCallbackSlot *slot,
                                        tcb_record *record,
                                        ScriptVmContext *context)
{
    if (slot->word_50 != 0) {
        ScriptVmThreadRecord *thread;
        ScriptChildCreatedCallback callback;

        thread = (ScriptVmThreadRecord *)(void *)record;
        callback = (ScriptChildCreatedCallback)(uintptr_t)slot->word_50;
        callback(&thread->slot_address, (uint32_t)(uintptr_t)context);
    }
}

/* Opcode bytes 0x7d/0x91 use a relative entry and stack word +4 as priority. */
uint32_t spawn_script_child_from_stack_priority(
    uint32_t *slot_address_field, ScriptVmContext *context, uint8_t **pc)
{
    TcbCallbackSlot *slot;
    tcb_record *record;
    uint32_t entry_offset;
    uint32_t priority_addend;

    entry_offset = read_script_operand_word(context, pc);
    priority_addend = load_script_word_at(context->registers[0][11] + 4u);
    slot = (TcbCallbackSlot *)(uintptr_t)*slot_address_field;
    record = create_script_vm_thread(
        slot, (uint8_t *)(uintptr_t)(context->registers[0][8] + entry_offset),
        priority_addend);
    notify_script_child_created(slot, record, context);
    return 1;
}

/* Opcode byte 0x98 uses two operands: relative entry offset, then priority. */
uint32_t spawn_script_child_with_priority_operand(
    uint32_t *slot_address_field, ScriptVmContext *context, uint8_t **pc)
{
    TcbCallbackSlot *slot;
    tcb_record *record;
    uint32_t entry_offset;
    uint32_t priority_addend;

    entry_offset = read_script_operand_word(context, pc);
    priority_addend = read_script_operand_word(context, pc);
    slot = (TcbCallbackSlot *)(uintptr_t)*slot_address_field;
    record = create_script_vm_thread(
        slot, (uint8_t *)(uintptr_t)(context->registers[0][8] + entry_offset),
        priority_addend);
    notify_script_child_created(slot, record, context);
    return 1;
}

/* Opcode bytes 0x7f/0x93 yield with a saturated (operand - 1) frame count. */
uint32_t yield_script_thread_for_countdown(uint32_t *slot_address_field,
                                           ScriptVmContext *context,
                                           uint8_t **pc)
{
    uint32_t countdown;

    (void)slot_address_field;
    countdown = read_script_operand_word(context, pc) - 1u;
    if ((countdown & 0x80000000u) != 0) {
        countdown = 0;
    }
    return (countdown << 8) + 3u;
}

/* Opcode byte 0x96 requests status 5 with entry and priority from the VM stack. */
uint32_t replace_script_thread_from_stack(uint32_t *slot_address_field,
                                          ScriptVmContext *context,
                                          uint8_t **pc)
{
    uint32_t entry_offset;

    (void)slot_address_field;
    entry_offset = read_script_operand_word(context, pc);
    context->registers[0][0] = context->registers[0][8] + entry_offset;
    context->registers[0][1] =
        *(const uint32_t *)(uintptr_t)(context->registers[0][11] + 4u);
    return 5;
}

/* Opcode byte 0x99 requests status 5 with entry offset and priority operands. */
uint32_t replace_script_thread_from_operands(uint32_t *slot_address_field,
                                             ScriptVmContext *context,
                                             uint8_t **pc)
{
    uint32_t entry_offset;

    (void)slot_address_field;
    entry_offset = read_script_operand_word(context, pc);
    context->registers[0][0] = context->registers[0][8] + entry_offset;
    context->registers[0][1] = read_script_operand_word(context, pc);
    return 5;
}

/* Opcode byte 0x07 applies the EE CVT.W.S rounding mode before storing. */
uint32_t convert_script_float_to_word(uint32_t *slot_address_field,
                                      ScriptVmContext *context, uint8_t **pc)
{
    float operand;
    int32_t converted;
    uint32_t destination;

    (void)slot_address_field;
    operand = read_script_operand_float(context, pc);
    converted = (int32_t)operand;
    destination = resolve_script_operand_token(context, pc);
    copy_four_script_bytes_forward((void *)(uintptr_t)destination, &converted);
    return 1;
}

extern uint32_t g_character_script_runtime_context_pointer_00470570;

/* Opcode byte 0x83 stores the audio-route state test in bank-0 word zero. */
uint32_t store_script_route_state_test_result(uint32_t *slot_address_field,
                                              ScriptVmContext *context,
                                              uint8_t **pc)
{
    uint32_t record_index;
    uint32_t base;

    (void)slot_address_field;
    (void)pc;
    record_index = *(const uint32_t *)(uintptr_t)context->registers[0][11];
    base = g_character_script_runtime_context_pointer_00470570;
    context->registers[0][0] = script_audio_route_state_probe(
        (const uint32_t *)(uintptr_t)(base + (record_index << 5) + 0x5c4u));
    return 1;
}

/* Opcode byte 0x84 yields when the selected route does not report state 3. */
uint32_t yield_script_thread_if_route_state_not_3(
    uint32_t *slot_address_field, ScriptVmContext *context, uint8_t **pc)
{
    uint32_t record_index;
    uint32_t base;
    uint32_t result;

    (void)slot_address_field;
    (void)pc;
    record_index = *(const uint32_t *)(uintptr_t)context->registers[0][11];
    base = g_character_script_runtime_context_pointer_00470570;
    result = script_audio_route_state_probe(
        (const uint32_t *)(uintptr_t)(base + (record_index << 5) + 0x5c4u));
    return result ? 1u : 3u;
}

/* Opcode byte 0x86 stores the current VM stack word in global 0x00470734. */
uint32_t store_script_stack_word_to_global_00470734(
    uint32_t *slot_address_field, ScriptVmContext *context, uint8_t **pc)
{
    (void)slot_address_field;
    (void)pc;
    store_global_word_00470734(*(const uint32_t *)(uintptr_t)context->registers[0][11]);
    return 1;
}

/* Opcode byte 0x85 registers the named global action record. */
uint32_t handle_script_register_global_action(uint32_t *slot_address_field,
                                              ScriptVmContext *context,
                                              uint8_t **pc)
{
    (void)slot_address_field;
    (void)context;
    (void)pc;
    register_script_global_action();
    return 1;
}
