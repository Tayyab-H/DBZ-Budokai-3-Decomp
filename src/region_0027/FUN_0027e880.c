#include "m2c_prelude.h"

M2C_UNK collect_render_node_graph();
M2C_UNK enqueue_render_graph_record();

void FUN_0027e880(u8 *arg0) {
    s32 temp_a0;
    s32 temp_a0_10;
    s32 temp_a0_11;
    s32 temp_a0_12;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a0_5;
    s32 temp_a0_6;
    s32 temp_a0_7;
    s32 temp_a0_8;
    s32 temp_a0_9;

    temp_a0 = M2C_FIELD(arg0, s32 *, 0xC);
    if (temp_a0 != 0) {
        collect_render_node_graph(temp_a0, 1);
    }
    temp_a0_2 = M2C_FIELD(arg0, s32 *, 0x10);
    if (temp_a0_2 != 0) {
        collect_render_node_graph(temp_a0_2, 1);
    }
    temp_a0_3 = M2C_FIELD(arg0, s32 *, 0x14);
    if (temp_a0_3 != 0) {
        collect_render_node_graph(temp_a0_3, 1);
    }
    temp_a0_4 = M2C_FIELD(arg0, s32 *, 0x18);
    if (temp_a0_4 != 0) {
        collect_render_node_graph(temp_a0_4, 1);
    }
    temp_a0_5 = M2C_FIELD(arg0, s32 *, 0x1C);
    if (temp_a0_5 != 0) {
        collect_render_node_graph(temp_a0_5, 1);
    }
    temp_a0_6 = M2C_FIELD(arg0, s32 *, 0x20);
    if (temp_a0_6 != 0) {
        collect_render_node_graph(temp_a0_6, 1);
    }
    temp_a0_7 = M2C_FIELD(arg0, s32 *, 0x24);
    if (temp_a0_7 != 0) {
        collect_render_node_graph(temp_a0_7, 1);
    }
    temp_a0_8 = M2C_FIELD(arg0, s32 *, 0x28);
    if (temp_a0_8 != 0) {
        collect_render_node_graph(temp_a0_8, 1);
    }
    temp_a0_9 = M2C_FIELD(arg0, s32 *, 0x2C);
    if (temp_a0_9 != 0) {
        collect_render_node_graph(temp_a0_9, 1);
    }
    temp_a0_10 = M2C_FIELD(arg0, s32 *, 0x30);
    if (temp_a0_10 != 0) {
        collect_render_node_graph(temp_a0_10, 1);
    }
    temp_a0_11 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_a0_11 != 0) {
        collect_render_node_graph(temp_a0_11, 1);
    }
    temp_a0_12 = M2C_FIELD(arg0, s32 *, 0x38);
    if (temp_a0_12 != 0) {
        enqueue_render_graph_record(temp_a0_12, 1);
    }
}
