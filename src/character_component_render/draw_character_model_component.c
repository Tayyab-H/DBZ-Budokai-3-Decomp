#include "m2c_prelude.h"

M2C_UNK pop_vu_register_states();
M2C_UNK process_transform_matrix_descriptor();
M2C_UNK push_vu_register_state();
M2C_UNK set_resource_translation_context();
M2C_UNK transform_vectors_with_vu_matrix();

void draw_character_model_component(void *arg0) {
    void *temp_v0;

    if (arg0 != NULL) {
        set_resource_translation_context(M2C_FIELD(arg0, s32 *, 0x18), M2C_FIELD(arg0, s32 *, 0x1C));
        push_vu_register_state(0);
        temp_v0 = M2C_FIELD(arg0, void **, 0x10);
        if (temp_v0 != NULL) {
            transform_vectors_with_vu_matrix(M2C_FIELD(temp_v0, s32 *, 0x408) + (M2C_FIELD(arg0, s32 *, 0x14) << 6));
        }
        process_transform_matrix_descriptor(M2C_FIELD(arg0, s32 *, 0));
        pop_vu_register_states(1);
    }
}
