#include "character_shot_animation_adjustment.h"
#include "character_animation_distance_delta.h"
#include <stdint.h>
extern unsigned char D_004E0660[];
void apply_character_shot_animation_adjustment(void *render_character, int32_t event_kind)
{
    uint8_t *character = (uint8_t *)render_character;
    if (*(int8_t *)(character + 0x1fce) > 0 && *(int8_t *)(character + 0x1ff8) > 0) {
        int32_t selection = -1;
        if (event_kind == 3) selection = 0;
        if (event_kind == 5) selection = 1;
        if (selection >= 0) {
            uint8_t *event_list = *(uint8_t **)(character + 0x1cf4);
            int32_t iteration = 0;
            if (0 < *(int16_t *)(event_list + 0x34)) {
                int32_t offset = 0;
                do {
                    int32_t event_index = *(int16_t *)(event_list + 0x36 + offset);
                    if (event_index > 0) {
                        uint8_t *metadata = D_004E0660 + event_index * 40;
                        if (metadata[0x15] == 0x11) {
                            int16_t weight = ((int16_t *)(metadata + 0x16))[selection];
                            apply_character_animation_distance_delta(-((weight * (100.0f + *(float *)(character + 0x1fb8))) / 100.0f), render_character, 0);
                        }
                    }
                    event_list = *(uint8_t **)(character + 0x1cf4);
                    iteration++;
                    offset += 2;
                } while (iteration < *(int16_t *)(event_list + 0x34));
            }
        }
    }
}
