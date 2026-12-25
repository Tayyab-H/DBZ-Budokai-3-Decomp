#include "character_animation_state.h"
#include "vector_math.h"
#include <stdint.h>
static inline void sub(float *out, const void *left, const void *right)
{
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(left)
        lqc2 vf2, 0(right)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
}
static inline void interpolate(void *out, const void *position, float fraction, const float *delta)
{
    uint32_t bits;
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(position)
        lqc2 vf2, 0(delta)
        mfc1 bits, fraction
        qmtc2 bits, vf3
        vsub.xyz vf2, vf2, vf1
        vaddax.xyz ACC, vf1, vf0
        vmaddx.xyz vf1, vf2, vf3
        sqc2 vf1, 0(out)
    }
}
void ease_character_animation_linked_spacing(void *animation_state)
{
    uint8_t *state = (uint8_t *)animation_state;
    float tmp[4] __attribute__((aligned(16)));
    if (*(int8_t *)(state + 0x1ff9)) {
        { uint8_t *linked = *(uint8_t **)(state + 0x1354) + 0x40; float *out = tmp; uint8_t *position = state + 0x40; sub(out,linked,position); }
        tmp[1] = 0.0f;
        scale_normalize_xyz_copy_and_return_length(13.0f, tmp, tmp);
        sub(tmp, *(uint8_t **)(state + 0x1354) + 0x40, tmp);
        interpolate(state + 0x40, state + 0x40, 0.1f, tmp);
    }
}

