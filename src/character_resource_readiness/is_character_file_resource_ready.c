#include "m2c_prelude.h"

s32 is_character_file_resource_ready(void *arg0)
{
    void *temp_v0;

    if ((arg0 == NULL) || (temp_v0 = M2C_FIELD(arg0, u8 **, 0x2C), (temp_v0 == NULL)) || (M2C_FIELD(temp_v0, s16 *, 4) == 3)) {
        return 1;
    }
    return 0;
}
