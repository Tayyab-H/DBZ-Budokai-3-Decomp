#include "m2c_prelude.h"

void select_character_transform_matrix_with_vu_save(s32 a0, s32 a1, s32 a2);

void select_character_transform_matrix(s32 a0, s32 a1) {
    select_character_transform_matrix_with_vu_save(a0, a1, 0);
}
