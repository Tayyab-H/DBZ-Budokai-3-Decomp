#include "m2c_prelude.h"

void advance_render_animation_node(s32, float);
M2C_UNK apply_render_position_vector();
M2C_UNK collect_render_queue_records();
M2C_UNK pop_render_state_record();
M2C_UNK push_render_state_record();
M2C_UNK set_resource_translation_context();
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;

typedef struct { s32 x0; s32 x4; s32 p8[3]; s32 x14; s32 x18; s32 x1C; s32 x20; } S;
void FUN_0029f350(S *arg0, S *arg1) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_s2;
    s32 temp_s2_2;

    temp_a0 = M2C_FIELD(arg0, s32 *, 0x18);
    switch (temp_a0) {
    case 0:
        break;
    case 1:
    case 2:
    default:
        if (M2C_FIELD(arg0, s32 *, 4) >= 0) {
            push_render_state_record(0);
            apply_render_position_vector(arg1);
            temp_s2 = M2C_FIELD(arg1, s32 *, 0x20);
            temp_a1 = M2C_FIELD(arg1, s32 *, 0x1C);
            temp_a0_2 = M2C_FIELD(arg1, s32 *, 0x18);
            D_00470704 = temp_a0_2;
            D_0047070C = temp_a1;
            D_00470708 = temp_s2;
            set_resource_translation_context(temp_a0_2, temp_a1);
            D_00470238 = temp_s2;
            advance_render_animation_node(arg1->p8[2], 1.0f);
            pop_render_state_record();
            collect_render_queue_records(arg1->p8[2]);
        }
        if (M2C_FIELD(arg0, s32 *, 0) >= 0) {
            push_render_state_record(0);
            apply_render_position_vector(arg1);
            temp_s2_2 = M2C_FIELD(arg1, s32 *, 0x20);
            temp_a1_2 = M2C_FIELD(arg1, s32 *, 0x1C);
            temp_a0_3 = M2C_FIELD(arg1, s32 *, 0x18);
            D_00470704 = temp_a0_3;
            D_0047070C = temp_a1_2;
            D_00470708 = temp_s2_2;
            set_resource_translation_context(temp_a0_3, temp_a1_2);
            D_00470238 = temp_s2_2;
            advance_render_animation_node(arg0->x1C, 1.0f);
            pop_render_state_record();
            collect_render_queue_records(arg0->x1C);
        }
        break;
    }
}
