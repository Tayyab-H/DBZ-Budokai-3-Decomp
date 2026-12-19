#include "m2c_prelude.h"

M2C_UNK FUN_002b5ef0();
M2C_UNK release_file_request();
M2C_UNK release_pool_block();
extern u8 *D_00470940;

void FUN_002e3250(void) {
    s32 temp_a0;
    s32 temp_a0_2;
    u8 *temp_a0_3;
    u8 *temp_a0_4;
    u8 *temp_s0;

    temp_s0 = D_00470940;
    if (temp_s0 != NULL) {
        M2C_FIELD(temp_s0, s16 *, 0x10) = (s16) (M2C_FIELD(temp_s0, s16 *, 0x10) - 1);
        if (M2C_FIELD(temp_s0, s16 *, 0x10) <= 0) {
            temp_a0 = M2C_FIELD(temp_s0, s32 *, 0);
            if (temp_a0 != 0) {
                release_file_request(temp_a0, 0);
            }
            temp_a0_2 = M2C_FIELD(temp_s0, s32 *, 4);
            if (temp_a0_2 != 0) {
                release_file_request(temp_a0_2, 0);
            }
            temp_a0_3 = M2C_FIELD(temp_s0, u8 **, 0xC);
            if (temp_a0_3 != NULL) {
                release_pool_block(temp_a0_3);
            }
            temp_a0_4 = M2C_FIELD(temp_s0, u8 **, 8);
            if (temp_a0_4 != NULL) {
                release_pool_block(temp_a0_4);
            }
            release_pool_block(temp_s0);
            D_00470940 = NULL;
            FUN_002b5ef0();
        }
    }
}
