#include "m2c_prelude.h"

M2C_UNK FUN_002b7690();
M2C_UNK flush_render_queue_records();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern void *D_0047090C;

void FUN_002b8c20(void *arg0) {
    s32 temp_a0;
    s32 temp_s0;

    temp_s0 = M2C_FIELD(arg0, s32 *, 0x30);
    temp_a0 = M2C_FIELD(D_0047090C, s32 *, 0xC);
    D_00470704 = temp_a0;
    D_0047070C = 0x1000;
    D_00470708 = 0;
    set_resource_translation_context(temp_a0, 0x1000);
    D_00470238 = 0;
    FUN_002b7690(temp_s0);
    flush_render_queue_records();
}
