#include "character_animation_state.h"
#include "render_data_context.h"
#include "vu_matrix_state.h"
#include <stdint.h>

typedef union ClipVector { __int128 quad; float v[4]; } ClipVector;

void update_character_view_projection_coordinates(void *character_state)
{
  uint8_t *state = (uint8_t *) character_state;
  ClipVector transformed;
  ClipVector input;
  float depth;
  {
    ClipVector *out=&input;
    const ClipVector *in=(const ClipVector *)(state+0x650);
  /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(in)
sqc2 vf1, 0(out)
}
  }
  if (*((int8_t *) (state + 0x1ff9)))
  {
    input.v[1] = *((float *) (state + 0x64));
  }
  else
  {
    input.v[1] = *((float *) (state + 0x44));
  }
  save_vu_matrix_and_load_optional(((uint8_t *) ((uintptr_t) g_render_data_base)) + 0x60);
  {
    ClipVector *dst=&transformed;
    const ClipVector *src=&input;
  /* VU0 macro code */
asm {
lqc2 vf1, 0(src)
vmulax.xyzw ACC, vf28, vf1x
vmadday.xyzw ACC, vf29, vf1y
vmaddaz.xyzw ACC, vf30, vf1z
vmaddw.xyzw vf1, vf31, vf0w
sqc2 vf1, 0(dst)
vmove.xyzw vf28, vf24
vmove.xyzw vf29, vf25
vmove.xyzw vf30, vf26
vmove.xyzw vf31, vf27
}
  }
  *((float *) (state + 0x1390)) = transformed.v[0];
  *((float *)(state+0x1394)) = transformed.v[1];
  depth = transformed.v[2];
  if (depth < 0.0f)
  {
    *((float *) (state + 0x1390)) /= -depth;
    *((float *) (state + 0x1394)) /= transformed.v[2];
  }
}



