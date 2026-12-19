#include "m2c_prelude.h"

u8 * allocate_pool_block();
M2C_UNK memset_001258f8();
extern M2C_UNK D_00469380[];

u8 *create_character_resource_buffer(s32 arg0) {
    u8 *temp_v0;

    if (arg0 == 0) {
        return NULL;
    }
    temp_v0 = allocate_pool_block(0x13A0, 1, &(*D_00469380), 0xB0);
    memset_001258f8(temp_v0, 0, 0x13A0);
    M2C_FIELD(temp_v0, u8 **, 4) = (u8 *) (temp_v0 + 0xA0);
    M2C_FIELD(temp_v0, s32 *, 0xC) = arg0;
    return temp_v0;
}
