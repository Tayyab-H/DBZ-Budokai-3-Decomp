#include "m2c_prelude.h"
#include <stdint.h>

typedef struct {
    u8 prefix[0x30];
    s32 cached_a, cached_b, cached_c;
    u32 reserved;
} EffectNode;
typedef struct {
    u32 mode, reserved;
    f32 time, previous_sample;
    volatile EffectNode *volatile nodes;
} EffectSamplingState;
typedef struct {
    u8 prefix[0x418];
    s32 node_count;
    EffectSamplingState sampling;
} EffectObject;
typedef struct {
    void *track;
    u32 reserved;
    EffectObject *object;
    void *work;
    u32 unused;
    u32 mode;
    s32 sample, block;
} EffectPayload;
typedef struct { u8 prefix[0x30]; EffectPayload payload; } EffectCallback;

extern u32 D_00470734, D_00470744;
extern u32 advance_pseudorandom_state(s32);
extern void release_pool_block(void *);
extern void unregister_callback_record_by_address(u8 *);
extern void apply_render_parameter_pair_if_second_nonzero(u32, f32, f32);
extern void store_effect_template_block_index(u32);
extern void process_masked_effect_track_set(void *, f32 *, f32);

void FUN_00247ab0(EffectCallback *callback)
{
    EffectPayload *effect = &callback->payload;
    EffectObject *object;
    u32 mode;
    volatile EffectSamplingState *sampling;

    switch (D_00470734) {
    case 0:
        effect->mode = 0x10000 | (advance_pseudorandom_state(0x20) % 5 + 1);
        effect->sample = advance_pseudorandom_state(0x20) % 5 + 1;
        break;
    case 1:
        effect->mode = 0x10007;
        effect->sample = 7;
        break;
    case 2:
        release_pool_block(effect->object);
        release_pool_block(effect->work);
        unregister_callback_record_by_address((u8 *)callback);
        D_00470744 = 0;
        return;
    case 3:
        effect->mode = 0x10008;
        effect->sample = 8;
        break;
    }

    object = effect->object;
    mode = effect->mode;
    sampling = &object->sampling;
    if (sampling->mode != mode) {
        s32 i;
        for (i = 0; i < object->node_count; ++i) {
            sampling->nodes[i].cached_a = -1;
            sampling->nodes[i].cached_b = -1;
            sampling->nodes[i].cached_c = -1;
        }
        sampling->previous_sample = -1.0f;
    }
    sampling->mode = mode;
    effect->object->sampling.time = 0.0f;
    apply_render_parameter_pair_if_second_nonzero((u32)(uintptr_t)effect->object, 0.0f, 1.0f);
    if (effect->track != 0) {
        store_effect_template_block_index(effect->block);
        process_masked_effect_track_set(effect->track, 0, (f32)effect->sample);
        store_effect_template_block_index(0);
    }
}
