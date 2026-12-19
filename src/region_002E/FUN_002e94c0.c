#include "m2c_prelude.h"

extern void FUN_002e9300(void);
M2C_UNK collect_and_render_records_for_node();
void prepare_and_render_timeline_record(s32 arg0, f32 arg1);
M2C_UNK set_resource_translation_context();
extern u8 *D_0046FDFC;
extern s32 D_00470238;
extern u8 *D_00470570;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern s32 D_005C9F14[];
extern s32 D_005C9F18[];
extern s32 D_005C9F1C[];
extern s32 D_005C9F68[];
extern s32 D_005C9F6C[];

void FUN_002e94c0(void) {
    s32 temp_a0;
    u8 *temp_s0;

    temp_s0 = D_0046FDFC;
    if ((M2C_FIELD(D_00470570, s8 *, 0x8975) != 1) && ((*D_005C9F14) != 0)) {
        if ((*D_005C9F18) == 0) {
            if ((*D_005C9F1C) != 0) {
                goto block_5;
            }
        } else {
block_5:
            temp_a0 = M2C_FIELD(temp_s0, s32 *, 0xE64);
            D_00470704 = temp_a0;
            D_0047070C = 0x04001000;
            D_00470708 = 0;
            set_resource_translation_context(temp_a0, 0x04001000);
            D_00470238 = 0;
            prepare_and_render_timeline_record(*M2C_FIELD(M2C_FIELD(temp_s0, u8 **, 0xE6C), s32 **, 0x1C), 0.0f);
        }
        if ((*D_005C9F18) != 0) {
            FUN_002e9300();
        }
        if (((*D_005C9F1C) != 0) && ((*D_005C9F68) != 0)) {
            collect_and_render_records_for_node((*D_005C9F68));
        }
        if ((*D_005C9F6C) != 0) {
            collect_and_render_records_for_node((*D_005C9F6C));
        }
    }
}
