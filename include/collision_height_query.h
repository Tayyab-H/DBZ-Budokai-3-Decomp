#ifndef DBZ3_COLLISION_HEIGHT_QUERY_H
#define DBZ3_COLLISION_HEIGHT_QUERY_H

#include <stdint.h>

typedef struct CollisionHeightQueryContext {
    uint32_t owner_address;
    uint32_t selector;
    uint16_t context_key;
    uint16_t unknown_0A;
    uint32_t result_word;
} CollisionHeightQueryContext;

float find_collision_surface_height_at_xz(float x, float z);
float query_collision_height(float x, float z,
                             CollisionHeightQueryContext *context);

#endif
