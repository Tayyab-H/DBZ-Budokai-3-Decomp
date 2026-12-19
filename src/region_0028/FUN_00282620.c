#include "m2c_prelude.h"

M2C_UNK FUN_002811d0();
s32 build_render_node_from_source(void *, f32);
M2C_UNK set_resource_translation_context();
typedef struct { s16 values[2]; } IndexTable;
extern IndexTable D_00470038;
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern void *D_0047081C;
extern void FUN_00281e40();

void FUN_00282620(void *arg0)
{
    IndexTable sp5C;
    M2C_UNK *var_v1;
    f32 temp_f1;
    s32 temp_a0;
    s32 temp_s3;
    void *temp_s0;
    void *temp_s2;

    temp_s0 = *(void **)((s8 *)arg0 + 0x30);
    FUN_002811d0(temp_s0);
    temp_f1 = *(f32 *)((s8 *)temp_s0 + 0xC) - D_004703BC;
    *(f32 *)((s8 *)temp_s0 + 0xC) = temp_f1;
    if (temp_f1 <= 0.0f) {
        *(s8 *)((s8 *)temp_s0 + 2) = 2;
        *(s8 *)((s8 *)temp_s0 + 8) = 2;
        temp_s2 = D_0047081C;
        sp5C = D_00470038;
        temp_s3 = *(s8 *)((s8 *)temp_s0 + 4);
        temp_a0 = *(s32 *)((s8 *)temp_s2 + 0xC);
        D_00470704 = temp_a0;
        D_0047070C = 0x6000;
        D_00470708 = 0;
        set_resource_translation_context(temp_a0, 0x6000);
        D_00470238 = 0;
        *(s32 *)((s8 *)temp_s0 + 0x38) =
            build_render_node_from_source(
                (*(void ***)((s8 *)*(void **)((s8 *)temp_s2 + 8) + 0x14))
                    [sp5C.values[(s16)temp_s3]], 0.0f);
        var_v1 = (M2C_UNK *)&FUN_00281e40;
        if (&FUN_00281e40 == (void *)0) {
            var_v1 = (void *)0;
        }
        *(M2C_UNK **)((s8 *)arg0 + 0x1C) = var_v1;
    }
}
