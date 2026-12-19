#include <stdint.h>
int32_t enqueue_character_animation_word_and_report_duplicate(void *character_state)
{
  char *state = (char *) character_state;
  int8_t read = *((int8_t *) (state + 0x1964));
  int8_t write = *((int8_t *) (state + 0x1965));
  int scan = *((int8_t *) (state + 0x1964));
  int duplicate = 0;
  int next;
  char *new_var;
  if (scan != write)
  {
    int value = *((int32_t *) (state + 0x17f4));
    do
    {
      if ((*((int32_t *) ((state + 0x18e4) + (scan * 4)))) == value)
      {
        duplicate = 1;
        break;
      }
      scan = (scan + 1) % 32;
    }
    while (scan != write);
  }
  next = (write + 1) % 32;
  if (((int8_t) read) == next)
  {
    *((int8_t *) (state + 0x1964)) = (read + 1) % 32;
  }
  new_var = state + 0x18e4;
  *((int32_t *) (new_var + ((*((int8_t *) (state + 0x1965))) * 4))) = *((int32_t *) (state + 0x17f4));
  *((int8_t *) (state + 0x1965)) = next;
  return duplicate;
}

