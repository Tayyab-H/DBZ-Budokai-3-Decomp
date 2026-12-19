#ifndef DBZ3_EFFECT_TRACK_UPDATES_H
#define DBZ3_EFFECT_TRACK_UPDATES_H

#include <stdint.h>

#ifndef DBZ3_ADDR_EFFECT_TRACK_DELTA_TIME
#define DBZ3_ADDR_EFFECT_TRACK_DELTA_TIME 0x0051cd24u
#endif

/* Pointer fields are stored as 32-bit target addresses. */
typedef struct EffectTrackState {
    uint32_t resource_address;   /* +0x00 */
    float elapsed_time;          /* +0x04 */
    uint32_t frame_index;        /* +0x08 */
    uint32_t word_0c;            /* +0x0C */
    uint32_t packed_selector;    /* +0x10; low 16 bits index a subrecord */
    float time_scale;            /* +0x14 */
    uint32_t enabled;            /* +0x18 */
    float parameter_1c;          /* +0x1C */
} EffectTrackState;

/* Target entries 0x001F5D50 and 0x001F5E20. */
void advance_effect_timeline_track(void *action_context);
void advance_effect_render_track(void *action_context);

#endif
