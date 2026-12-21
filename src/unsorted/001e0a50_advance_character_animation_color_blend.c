#include "common.h"
#include <stddef.h>

typedef struct {
    f32 weight;
    u32 key;
    u8 first_rgb[4];
    u8 second_rgb[4];
} FadeColorRecord;

typedef struct {
    u8 earlier_actor_fields[0x186C];
    s32 record_count;
    FadeColorRecord current;
    FadeColorRecord previous;
} ActorFadeColors;

typedef char FadeColorLayout[(sizeof(FadeColorRecord) == 0x10 &&
                              offsetof(ActorFadeColors, current) == 0x1870 &&
                              offsetof(ActorFadeColors, previous) == 0x1880) ? 1 : -1];

void advance_character_animation_color_blend(ActorFadeColors *actor)
{
    if (actor->record_count >= 2 && actor->current.weight < 1.0f) {
        f32 current_weight;
        f32 previous_weight;

        actor->previous.first_rgb[0] = (u32)((f32)(u32)actor->previous.first_rgb[0] * actor->previous.weight);
        actor->previous.first_rgb[1] = (u32)((f32)(u32)actor->previous.first_rgb[1] * actor->previous.weight);
        actor->previous.first_rgb[2] = (u32)((f32)(u32)actor->previous.first_rgb[2] * actor->previous.weight);
        actor->previous.second_rgb[0] = (u32)((f32)(u32)actor->previous.second_rgb[0] * actor->previous.weight);
        actor->previous.second_rgb[1] = (u32)((f32)(u32)actor->previous.second_rgb[1] * actor->previous.weight);
        actor->previous.second_rgb[2] = (u32)((f32)(u32)actor->previous.second_rgb[2] * actor->previous.weight);

        current_weight = actor->current.weight;
        previous_weight = 1.0f - current_weight;
        actor->current.first_rgb[0] = (u32)((f32)(u32)actor->current.first_rgb[0] * current_weight
                                             + (f32)(u32)actor->previous.first_rgb[0] * previous_weight);
        actor->current.first_rgb[1] = (u32)((f32)(u32)actor->current.first_rgb[1] * current_weight
                                             + (f32)(u32)actor->previous.first_rgb[1] * previous_weight);
        actor->current.first_rgb[2] = (u32)((f32)(u32)actor->current.first_rgb[2] * current_weight
                                             + (f32)(u32)actor->previous.first_rgb[2] * previous_weight);
        actor->current.second_rgb[0] = (u32)((f32)(u32)actor->current.second_rgb[0] * current_weight
                                              + (f32)(u32)actor->previous.second_rgb[0] * previous_weight);
        actor->current.second_rgb[1] = (u32)((f32)(u32)actor->current.second_rgb[1] * current_weight
                                              + (f32)(u32)actor->previous.second_rgb[1] * previous_weight);
        actor->current.second_rgb[2] = (u32)((f32)(u32)actor->current.second_rgb[2] * current_weight
                                              + (f32)(u32)actor->previous.second_rgb[2] * previous_weight);
        actor->current.weight += previous_weight * actor->previous.weight;
    }
}
