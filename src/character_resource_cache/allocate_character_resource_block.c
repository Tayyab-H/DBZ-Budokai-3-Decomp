#include "m2c_prelude.h"

s32 allocate_pool_block(s32, s32, void *, s32);
extern s32 D_00469250[];
extern s32 D_004B41F0[];

s32 allocate_character_resource_block(s32 arg0, s32 arg1) {
    if (D_004B41F0[arg0] == 0) {
        return allocate_pool_block(arg1, 0, D_00469250, 0x1B8);
    }
    return allocate_pool_block(arg1, 1, D_00469250, 0x1BA);
}
