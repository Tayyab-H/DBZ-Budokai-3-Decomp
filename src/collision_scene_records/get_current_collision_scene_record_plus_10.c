#include "m2c_prelude.h"

extern u8 D_0044A240[];
extern u8 D_0044AE6C[];
extern s32 D_0051CCE0[];
extern s32 D_0051CD20[];

u8 *get_current_collision_scene_record_plus_10(void) {
    return &(*D_0044A240) + (*(s32 *)(((*D_0051CD20) << 5) + (&(*D_0044AE6C) + ((*D_0051CCE0) * 0x5C))) * 0x50) + 0x10;
}
