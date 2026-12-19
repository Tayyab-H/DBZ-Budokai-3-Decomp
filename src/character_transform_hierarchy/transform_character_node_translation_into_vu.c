#include "m2c_prelude.h"

void transform_character_node_translation_into_vu(s32 arg0) {
    /* VU0 macro code */
    asm {
        lqc2 vf1, 0(arg0)
        vmulax.xyzw acc, vf28, vf1x
        vmadday.xyzw acc, vf29, vf1y
        vmaddaz.xyzw acc, vf30, vf1z
        vmaddw.xyzw vf31, vf31, vf0w
    }
}
