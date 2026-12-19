#include <stdint.h>

/* The callers pass different record types; only this shared word offset is
 * established so far. */
void set_record_word_0x38_to_minus_one(void *record)
{
    *(int32_t *)((uint8_t *)record + 0x38) = -1;
}
