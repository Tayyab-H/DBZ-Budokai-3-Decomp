#include "m2c_prelude.h"

M2C_UNK FUN_001f0810();
M2C_UNK FUN_001f0830();
M2C_UNK FUN_002b7690();
M2C_UNK flush_render_queue_records();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern void *D_0047090C;
extern void FUN_002b84f0();

void FUN_002b8540(void *arg0) {
    void *var_v1;
    f32 temp_f1;
    s32 temp_a0;
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x30);
    temp_a0 = M2C_FIELD(D_0047090C, s32 *, 0xC);
    D_00470704 = temp_a0;
    D_0047070C = 0x1000;
    D_00470708 = 0;
    set_resource_translation_context(temp_a0, 0x1000);
    D_00470238 = 0;
    FUN_002b7690(temp_s0);
    flush_render_queue_records();
    temp_f1 = M2C_FIELD(temp_s0, f32 *, 0x68) - D_004703BC;
    M2C_FIELD(temp_s0, f32 *, 0x68) = temp_f1;
    if (temp_f1 <= 0.0f) {
        FUN_001f0830(0x15, 0);
        FUN_001f0810(0xA, 0);
        var_v1 = (void *)&FUN_002b84f0;
        if ((void *)&FUN_002b84f0 == NULL) {
            var_v1 = NULL;
        }
        M2C_FIELD(arg0, void **, 0x1C) = var_v1;
    }
}
