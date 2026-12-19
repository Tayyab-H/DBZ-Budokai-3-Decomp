#include "m2c_prelude.h"

extern s32 D_00470260;

void set_render_alpha_factor(f32 fparg0)
{
  D_00470260 = (s32)(255.0f - (255.0f * fparg0)) * 0x10;
}

