#include "character_animation_state.h"
#include "character_motion_constraints.h"
#include "render_data_context.h"
#include <stdint.h>

void update_character_animation_pair_state(void *character_state)
{
  uint8_t *context = (uint8_t *) g_render_data_base;
  uint8_t *state = (uint8_t *) character_state;
  float step;
  uint8_t *dst;
  uint8_t *src;
  update_character_animation_playback(state + 0x650);
  update_character_animation_playback(state + 0xcd0);
  step = (*((float *) (state + 0xc9c))) * (*((float *) (context + 0x88f0)));
  if (!((*((float *) (state + 0x1808))) <= 0.0f))
  {
    *((float *) (state + 0x1808)) -= step;
  }
  if ((*((float *) (state + 0x1808))) < 0.0f)
  {
    *((float *) (state + 0x1808)) = 0.0f;
  }
  if ((*((int8_t *) (state + 0x1ff8))) == (-1))
  {
    *((float *) (state + 0x189c)) += *((float *) (context + 0x88f0));
  }
  else
  {
    *((float *) (state + 0x189c)) = 0.0f;
  }
  apply_masked_motion_matrix_offsets(state + 0x650, 0xffffffffu);
  dst = state + 0x80;
  src = state + 0x650;
  /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
  *((float *) (state + 0x84)) += *(*((float **) (state + 0xb94)));
  {
    uint8_t *dst2 = state + 0x60;
    uint8_t *src2 = state + 0x650;
    /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(src2)
sqc2 vf1, 0(dst2)
}
  }
  if (!*(int8_t *)(state+0x1ff9)) {
    *(float *)(state+0x64)=*(float *)(state+0x44);
    return;
  }
  *(float *)(state+0x64)=*(float *)(state+0x44);
}
