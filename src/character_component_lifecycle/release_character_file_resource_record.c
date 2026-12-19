#include "m2c_prelude.h"

M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK release_pool_block();

void release_character_file_resource_record(u8 *arg0) {
    if (arg0 != NULL) {
        if (M2C_FIELD(arg0, s32 *, 0x20) != 0) {
            release_file_work_reference(M2C_FIELD(arg0, s32 *, 0x28));
        } else {
            release_file_request(M2C_FIELD(arg0, s32 *, 0x28), 0);
        }
        release_pool_block(arg0);
    }
}
