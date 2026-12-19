#include "m2c_prelude.h"

extern M2C_UNK D_0044A240[];
extern M2C_UNK D_0044AE6C[];
extern s32 D_0051CCE0[];
extern s32 D_0051CD20[];

u8 *get_current_collision_scene_record(void) {
    s32 a = *D_0051CCE0;
    s32 b = *D_0051CD20;
    s32 idx = *(s32 *)((u8 *)&(*D_0044AE6C) + (a * 0x5C) + (b << 5));
    return (u8 *)&(*D_0044A240) + ((idx * 5) << 4);
}
