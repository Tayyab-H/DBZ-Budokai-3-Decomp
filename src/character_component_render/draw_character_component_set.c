#include "m2c_prelude.h"

M2C_UNK draw_character_cloth_grid_from_slot();
M2C_UNK draw_character_model_component();

typedef struct {
    u8 pad[0x20];
    s32 components[2];
    s32 cloth[1];
    u8 pad2;
    s8 count;
    s8 cloth_count;
} ComponentSet;

void draw_character_component_set(ComponentSet *arg0)
{
    s32 i;
    if (arg0 != 0) {
        for (i = 0; i < arg0->count; i++) {
            draw_character_model_component(arg0->components[i]);
        }
        for (i = 0; i < arg0->cloth_count; i++) {
            draw_character_cloth_grid_from_slot(arg0->cloth[i]);
        }
    }
}
