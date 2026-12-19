#include <stdint.h>

/* Target 0x001D9B20. Reset the 64-entry halfword queue cursors. */
void reset_character_animation_state_queue(void *character_state);


/* Target 0x001D9AB0. Queue a signed halfword value in a 64-entry ring. */
void enqueue_character_animation_state_value(void *character_state, int32_t requested_value)
{
  volatile uint8_t * const state = (volatile uint8_t *) character_state;
  const int8_t old_write_index = *((const volatile int8_t *) ((const void *) (state + 0x19e7u)));
  int32_t incremented_index = ((int32_t) old_write_index) + 1;
  int32_t next_write_index = incremented_index & 0x3f;
  int8_t old_read_index;
  int32_t incremented_read_index;
  int32_t next_read_index;
  int8_t write_index_for_store;
  uintptr_t entry_address;
  int32_t value = requested_value;
  int new_var;
  if ((incremented_index < 0) && (next_write_index != 0))
  {
    next_write_index -= 0x40;
  }
  old_read_index = *((const volatile int8_t *) ((const void *) (state + 0x19e6u)));
  incremented_read_index = ((int32_t) old_read_index) + 1;
  if (((int32_t) old_read_index) == next_write_index)
  {
    next_read_index = incremented_read_index & 0x3f;
    if ((incremented_read_index < 0) && (next_read_index != 0))
    {
      next_read_index -= 0x40;
    }
    *((volatile int8_t *) ((void *) (state + 0x19e6u))) = (int8_t) next_read_index;
  }
  if (value == (-1))
  {
    value = *((const volatile int32_t *) ((const void *) (state + 0x0b70u)));
  }
  write_index_for_store = *((const volatile int8_t *) ((const void *) (state + 0x19e7u)));
  entry_address = (uintptr_t) (((int32_t) write_index_for_store) * 2);
  entry_address = ((uintptr_t) state) + entry_address;
  *((volatile int16_t *) (entry_address + 0x1966u)) = (int16_t) value;
  *((volatile int8_t *) ((void *) (state + 0x19e7u))) = (int8_t) next_write_index;
}



/* Target 0x001D9BF0. Reset the 32-entry word queue cursors. */
void reset_character_animation_word_queue(void *character_state);


/* Target 0x001D9B30. Append the current word and report whether it was queued. */
int32_t enqueue_character_animation_word_and_report_duplicate(
    void *character_state);

