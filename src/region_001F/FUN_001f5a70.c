#include "m2c_prelude.h"

M2C_UNK copy_masked_effect_rows_from_block();
M2C_UNK store_effect_template_block_index();

void FUN_001f5a70(void *arg0) {
    void *temp_a0;

    temp_a0 = M2C_FIELD(arg0, void **, 0x10);
    if (M2C_FIELD(temp_a0, s32 *, 0) != 0) {
        store_effect_template_block_index(M2C_FIELD(temp_a0, s16 *, 0xE));
        copy_masked_effect_rows_from_block(0);
        store_effect_template_block_index(0);
    }
}
