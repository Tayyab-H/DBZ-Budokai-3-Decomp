#include "m2c_prelude.h"

typedef struct {
    u8 pad00[4];
    u32 enabled;
    u8 pad08[8];
    u32 resource;
    u32 flags;
    s16 horizontal_tiles;
    s16 variant;
    u8 pad1C[4];
    f32 origin[4];
    f32 bounds[4];
    f32 texture_window[4];
    f32 scale[4];
} RenderIconRecord;

typedef struct {
    u8 pad00[0xC];
    u32 icon_resource;
} SceneIconResources;

typedef struct {
    u8 pad00[0x14];
    RenderIconRecord *icons[8];
} SceneIconRenderList;

typedef struct {
    u8 pad00[0x18];
    s16 selection[8];
} SceneIconSelection;

extern RenderIconRecord *acquire_render_record_buffer(void *, f32);
extern void *memset_001258f8(void *, s32, s32);

extern const SceneIconResources *D_00470994;

void FUN_0030b130(const void *unused,
                 SceneIconRenderList *output, const SceneIconSelection *input)
{
    const SceneIconResources *resources;
    RenderIconRecord *record;
    s16 x, y;
    s32 index;
    const u8 *next_selection;
    u8 *next_output;

    index = 0;
    next_selection = (const u8 *)input;
    resources = D_00470994;
    next_output = (u8 *)output;
    do {
        s32 selection = *(const s16 *)(next_selection + 0x18);
        if (selection >= 65 || selection < 0) {
            *(RenderIconRecord **)(next_output + 0x14) = 0;
        } else {
            x = (s16)((selection % 18) * 24);
            y = (s16)((selection / 18) * 24);
            record = (*(RenderIconRecord **)(next_output + 0x14) = acquire_render_record_buffer(0, 0.0f));
            memset_001258f8(record, 0, 0x60);
            record->enabled = 1;
            record->resource = resources->icon_resource;
            record->flags = 0x4000;
            record->horizontal_tiles = 18;
            record->variant = 0;
            record->origin[0] = 0.0f;
            record->origin[1] = 0.0f;
            record->origin[2] = 0.0f;
            record->origin[3] = 1.0f;
            record->bounds[1] = -11.0f;
            record->bounds[3] = 11.0f;
            record->bounds[0] = -11.0f;
            record->bounds[2] = 11.0f;
            record->texture_window[1] = 1.0f + (f32)y;
            record->texture_window[0] = 1.0f + (f32)x;
            record->texture_window[2] = 22.0f + (f32)x;
            record->texture_window[3] = 22.0f + (f32)y;
            record->scale[0] = 1.0f;
            record->scale[1] = 1.0f;
            record->scale[2] = 1.0f;
            record->scale[3] = 1.0f;
        }
        index++;
        next_selection += 2;
        next_output += 4;
    } while (index < 8);
}
