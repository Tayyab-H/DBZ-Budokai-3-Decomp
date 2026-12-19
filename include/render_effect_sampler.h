#ifndef BUDOKAI3_RENDER_EFFECT_SAMPLER_H
#define BUDOKAI3_RENDER_EFFECT_SAMPLER_H

#include "m2c_prelude.h"

/* Resolve the active segment before sampling its effect track into eight floats. */
void sample_render_effect_scale_from_segment_chain(f32 time, void *segment,
                                                   void *output, s32 previous_key);
void sample_render_effect_scale(f32 time, void *track, void *output,
                                      s32 previous_key);

#endif
