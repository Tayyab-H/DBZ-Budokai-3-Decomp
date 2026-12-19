#include "m2c_prelude.h"

typedef struct SpriteScriptArgs {
    s32 edge_rule;
    s32 palette;
    s32 image_index;
    s32 object_index;
} SpriteScriptArgs;

typedef struct SpriteDimensions {
    u8 reserved[0x10];
    s16 width, height;
} SpriteDimensions;

typedef struct SpriteRecord {
    u32 reserved00;
    const u8 *images;
    s32 image_index;
    s32 palette;
    u32 render_flags;
    u32 alignment_flags;
    u8 reserved18[0x18];
    f32 left, top, left_w, top_w;
    f32 right, bottom, right_w, bottom_w;
    f32 width, height;
    u8 reserved58[8];
    f32 min_x, min_y;
    u8 reserved68[8];
    f32 max_x, max_y;
    u8 reserved78[8];
    f32 center_x, center_y;
} SpriteRecord;

extern u8 D_005BC9E0[];

s32 FUN_002ab4f0(s32 **owner, u8 *script)
{
    const s32 *owner_index = *owner;
    const SpriteScriptArgs *args = *(const SpriteScriptArgs **)(script + 0x2C);
    s32 context = *owner_index;
    s32 object = args->object_index;
    s32 image = args->image_index;
    s32 palette = args->palette;
    s32 edge = args->edge_rule;
    SpriteRecord *sprite = (SpriteRecord *)(D_005BC9E0 +
        (u32)context * 0x1A0u + (u32)object * 0xD0u);
    const u8 *base = sprite->images;
    const u32 *offsets = (const u32 *)(base + *(const u32 *)(base + 0x14));
    const SpriteDimensions *current =
        (const SpriteDimensions *)(base + offsets[image]);
    f32 half;

    sprite->image_index = image;
    sprite->palette = palette;
    sprite->width = (f32)current->width;
    sprite->height = (f32)current->height;
    sprite->left = 0.0f;
    sprite->top = 0.0f;
    sprite->left_w = 1.0f;
    sprite->top_w = 1.0f;
    if (edge == 1)
        sprite->right = sprite->width;
    else
        sprite->right = sprite->width - 0.5f;
    sprite->bottom = sprite->height;
    sprite->right_w = 1.0f;
    sprite->bottom_w = 1.0f;
    if (sprite->alignment_flags & 1u) {
        half = 0.5f * sprite->width;
        sprite->min_x = sprite->center_x - half;
        sprite->max_x = sprite->center_x + half;
    } else {
        sprite->max_x = sprite->min_x + sprite->width;
    }
    if (sprite->alignment_flags & 2u) {
        half = 0.5f * sprite->height;
        sprite->min_y = sprite->center_y - half;
        sprite->max_y = sprite->center_y + half;
    } else {
        sprite->max_y = sprite->min_y + sprite->height;
    }
    return 1;
}
