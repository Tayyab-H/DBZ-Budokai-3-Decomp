#include <stdint.h>

extern uint32_t advance_pseudorandom_state(int32_t step_count);

typedef struct {
    uint8_t pad0[8];
    uint8_t *desc;
    uint8_t pad1[0x1C - 0xC];
    int16_t stage;
    uint8_t pad2[0xC0 - 0x1E];
} Row;

extern Row D_0058BBB0[];

int32_t roll_character_animation_mode_rate_gate(void *character_state)
{
  uint8_t *c = (uint8_t *) character_state;
  Row *row = &D_0058BBB0[*((int32_t *) (c + 0x1350))];
  int p;
  uint8_t *d;
  float new_var;
  float b = 0.2f * (*((float *) (c + 0x17c4)));
  d = row->desc;
  new_var = 0.8f;
  if ((*((float *) (c + 0x17c0))) < b)
  {
    p = d[0x121];
  }
  else
  {
    p = d[0x120];
  }
  if (row->stage >= 2)
  {
    p = (int32_t) (new_var * (float) p);
  }
  return ((advance_pseudorandom_state(0x20) / 10u) % 100u) < (uint32_t)p;
}

