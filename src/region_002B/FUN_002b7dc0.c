#include "m2c_prelude.h"

M2C_UNK collect_render_node_graph();

void FUN_002b7dc0(u8 *arg0) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a0_5;
    s32 temp_a0_6;
    s32 temp_a0_7;
    s32 temp_a0_8;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s2_3;
    u8 *var_s1;
    u8 *var_s1_2;
    u8 *var_s1_3;

    temp_a0 = M2C_FIELD(arg0, s32 *, 0);
    if (temp_a0 != 0) {
        collect_render_node_graph(temp_a0, 1);
    }
    var_s2 = 0;
    var_s1 = arg0;
    do {
        temp_a0_2 = M2C_FIELD(var_s1, s32 *, 4);
        if (temp_a0_2 != 0) {
            collect_render_node_graph(temp_a0_2, 1);
        }
        var_s2 += 1;
        var_s1 += 4;
    } while (var_s2 < 2);
    temp_a0_3 = M2C_FIELD(arg0, s32 *, 0xC);
    if (temp_a0_3 != 0) {
        collect_render_node_graph(temp_a0_3, 1);
    }
    var_s2_2 = 0;
    var_s1_2 = arg0;
    do {
        temp_a0_4 = M2C_FIELD(var_s1_2, s32 *, 0x10);
        if (temp_a0_4 != 0) {
            collect_render_node_graph(temp_a0_4, 1);
        }
        var_s2_2 += 1;
        var_s1_2 += 4;
    } while (var_s2_2 < 0xC);
    var_s2_3 = 0;
    var_s1_3 = arg0;
    do {
        temp_a0_5 = M2C_FIELD(var_s1_3, s32 *, 0x40);
        if (temp_a0_5 != 0) {
            collect_render_node_graph(temp_a0_5, 1);
        }
        var_s2_3 += 1;
        var_s1_3 += 4;
    } while (var_s2_3 < 2);
    temp_a0_6 = M2C_FIELD(arg0, s32 *, 0x48);
    if (temp_a0_6 != 0) {
        collect_render_node_graph(temp_a0_6, 1);
    }
    temp_a0_7 = M2C_FIELD(arg0, s32 *, 0x4C);
    if (temp_a0_7 != 0) {
        collect_render_node_graph(temp_a0_7, 1);
    }
    temp_a0_8 = M2C_FIELD(arg0, s32 *, 0x50);
    if (temp_a0_8 != 0) {
        collect_render_node_graph(temp_a0_8, 1);
    }
}
