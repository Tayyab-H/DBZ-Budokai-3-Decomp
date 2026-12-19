#ifndef DBZB3_SHARED_STATE_MASK_CONTEXT_H
#define DBZB3_SHARED_STATE_MASK_CONTEXT_H

#include "atr_track_processing.h"

#include <stdint.h>

typedef struct AtrEffectListNode {
    uint8_t unknown_00_to_33[0x34];
    uint32_t forward_34;
    uint32_t backward_38;
    uint32_t unknown_3c;
} AtrEffectListNode;

typedef struct AtrEffectKeyframe {
    AtrEffectVector vector_00;
    AtrEffectVector vector_10;
    AtrEffectVector delta_20;
    float scale_30;
    uint32_t forward_34;
    uint32_t backward_38;
    int32_t key_index_3c;
} AtrEffectKeyframe;

typedef struct AtrEffectSlot {
    AtrEffectKeyframe entries[60];
    AtrEffectListNode sentinel_f00;
    AtrEffectListNode sentinel_f40;
} AtrEffectSlot;

typedef struct SharedStateMaskContext {
    AtrEffectSlot atr_effect_slots[5];
    uint32_t active_effect_ring_index_4d80;
    int16_t active_effect_count_4d84;
    uint16_t effect_context_mask_4d86;
} SharedStateMaskContext;

/*
 * Symbolic replacement for the pointer word at 0x00470130. In the USA image
 * it points to the object whose observed fields include the effect ring index
 * at 0x005c2000, the active-effect count at 0x005c2004, and the effect mask
 * at 0x005c2006. Wider object semantics remain unresolved.
 */
extern volatile SharedStateMaskContext * volatile
    g_shared_state_mask_context;

#endif
