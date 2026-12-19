#include "m2c_prelude.h"

M2C_UNK FUN_00209450();
M2C_UNK cleanup_callback_record_registry();
M2C_UNK dispatch_scene_effect_callback_for_current_row();
M2C_UNK retire_tcb_record();
extern s32 D_0051CD84[];
extern s32 D_0051CD88[];
extern s32 D_0051CD8C[];
extern s32 D_0051CD90[];
extern s32 D_0051CD94[];
extern s32 D_0051CD98[];
extern s32 D_0051CD9C[];

void retire_background_render_tasks(void) {
    if ((*D_0051CD84) != 0) {
        retire_tcb_record((*D_0051CD84));
        (*D_0051CD84) = 0;
    }
    if ((*D_0051CD88) != 0) {
        retire_tcb_record((*D_0051CD88));
        (*D_0051CD88) = 0;
    }
    if ((*D_0051CD8C) != 0) {
        retire_tcb_record((*D_0051CD8C));
        (*D_0051CD8C) = 0;
    }
    if ((*D_0051CD90) != 0) {
        retire_tcb_record((*D_0051CD90));
        (*D_0051CD90) = 0;
    }
    if ((*D_0051CD94) != 0) {
        retire_tcb_record((*D_0051CD94));
        (*D_0051CD94) = 0;
    }
    if ((*D_0051CD98) != 0) {
        retire_tcb_record((*D_0051CD98));
        (*D_0051CD98) = 0;
    }
    if ((*D_0051CD9C) != 0) {
        retire_tcb_record((*D_0051CD9C));
        (*D_0051CD9C) = 0;
    }
    dispatch_scene_effect_callback_for_current_row();
    cleanup_callback_record_registry();
    FUN_00209450(0x02000000, 1);
}
