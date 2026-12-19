/* Behavior reconstruction of a shared scene audio-route setup callback. */
#include "scene_audio_route_defaults.h"

#include <stdint.h>

#include "audio_routes.h"

extern void set_audio_route_gain(float gain, int route_index);
extern void set_audio_route_state(int route_index, char state);

void initialize_scene_audio_route_zero(void)
{
    const float initial_gain = *(volatile const float *)(uintptr_t)
        DBZ3_ADDR_SCENE_AUDIO_ROUTE_INITIAL_GAIN;

    set_audio_route_gain(initial_gain, 0);
    (void)request_audio_resource_on_route(0, 0x000210a8u, 0);
    set_audio_route_state(0, 0);
}
