#include "m2c_prelude.h"
#include <stddef.h>

typedef struct PartRecord PartRecord;
typedef struct CharacterClothComponent CharacterClothComponent;

typedef struct ComponentSet {
    PartRecord *components[8];
    void *file_components[2];
    CharacterClothComponent *cloth[1];
    s8 count;
    s8 file_count;
    s8 cloth_count;
    u8 pad2f[18];
    s8 flag;
} ComponentSet;

typedef char ComponentSetLayout[
    (offsetof(ComponentSet, cloth) == 0x28 &&
     offsetof(ComponentSet, count) == 0x2c &&
     offsetof(ComponentSet, cloth_count) == 0x2e &&
     offsetof(ComponentSet, flag) == 0x41) ? 1 : -1];

void FUN_001d3d10(void *component, s32 mode);
void update_character_cloth_component(CharacterClothComponent *component);
void refresh_character_resource_buffer_transforms(PartRecord *component);
void noop_character_cloth_update_hook(void *component);
f32 get_render_scalar_value(void);
void set_render_scalar_value(f32 frame_step);

void update_character_component_set(ComponentSet *arg0)
{
    f32 frame;
    s32 i;
    s32 pass;

    if (!arg0)
        return;
    frame = get_render_scalar_value();
    if (frame <= 0.0f)
        return;
    set_render_scalar_value(3.0f * frame);

    if (arg0) {
        for (i = 0; i < arg0->count; i++)
            refresh_character_resource_buffer_transforms(arg0->components[i]);
        {
            s32 j;
            for (j = 0; j < arg0->cloth_count; j++)
                noop_character_cloth_update_hook(arg0->cloth[j]);
        }
    }

    pass = 15;
    {
        s32 j;
        for (j = 0; j < arg0->count; j++)
            FUN_001d3d10(arg0->components[j], 0);
    }
    for (i = 0; i < arg0->cloth_count; i++)
        update_character_cloth_component(arg0->cloth[i]);

    do {
        {
            s32 j;
            for (j = 0; j < arg0->count; j++)
                FUN_001d3d10(arg0->components[j], 1);
        }
        for (i = 0; i < arg0->cloth_count; i++)
            update_character_cloth_component(arg0->cloth[i]);
    } while (--pass);

    set_render_scalar_value(frame);
}
