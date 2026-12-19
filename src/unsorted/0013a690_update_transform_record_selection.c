#include "transform_record_pool.h"
#include "vector_math.h"

int update_transform_record_selection(TransformRecord50 *record,
                                      const TransformSelectionQuery *query)
{
    const MotionVector4 *color;
    uint16_t mode, fade_flags;
    float distance, fade, luminance;

    if (!(record->flags & 3u))
        return 0;
    color = &record->color_vector;
    mode = (uint16_t)record->selection_mode;
    switch (mode) {
    case 0:
        record->sort_value = 0.299f * color->x + 0.587f * color->y + 0.114f * color->z;
        record->alpha = 1.0f;
        break;
    case 1:
        fade_flags = (uint16_t)(record->flags & 0x30u);
        if (fade_flags == 0u) {
            record->alpha = 1.0f;
        } else {
            /* The retail VU helper reads an aligned 16-byte vector from
             * each address. Both positions begin at offset zero. */
            distance = distance_between_xyz_points(
                (const float *)(const void *)&record->position,
                (const float *)(const void *)&query->position);
            distance -= query->distance_bias;
            if (distance <= record->fade_start) {
                record->alpha = 1.0f;
            } else if (!(distance < record->fade_end)) {
                record->alpha = 0.0f;
            } else {
                if (record->fade_end != record->fade_start)
                    fade = (distance - record->fade_start) /
                           (record->fade_end - record->fade_start);
                else {
                    /* Keep the ordered test: unordered selects zero. */
                    float delta = distance - record->fade_start;
                    if (!(delta < 0.0f))
                        fade = 0.0f;
                    else
                        fade = 1.0f;
                }
                if (fade_flags & 0x20u)
                    record->alpha = 1.0f - fade * fade;
                else if (fade_flags & 0x10u)
                    record->alpha = 1.0f - fade;
            }
        }
        if (record->alpha <= 0.0f)
            return 0;
        luminance = 0.299f * color->x + 0.587f * color->y + 0.114f * color->z;
        record->sort_value = luminance;
        record->sort_value = luminance * record->alpha;
        break;
    case 2:
    default:
        return 0;
    }
    return 1;
}
