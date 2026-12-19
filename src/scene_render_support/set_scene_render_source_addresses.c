#include "m2c_prelude.h"

extern s32 D_00470638;
extern s32 D_00470640;

void set_scene_render_source_addresses(s32 arg0, s32 arg1) {
    D_00470638 = arg0;
    D_00470640 = arg1;
}
