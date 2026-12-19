#include "m2c_prelude.h"

M2C_UNK memset_001258f8();
extern u8 D_0044AE64[];
extern s32 D_00470630;

s32 *get_scene_resource_file_id_for_row(s32 arg0) {
    memset_001258f8(&D_00470630, 0, 4);
    D_00470630 = *(s32 *)(D_0044AE64 + (arg0 * 0x5C));
    return &D_00470630;
}
