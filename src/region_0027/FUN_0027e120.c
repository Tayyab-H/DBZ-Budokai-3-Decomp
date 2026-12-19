#include "m2c_prelude.h"

M2C_UNK FUN_002828f0();
M2C_UNK FUN_002829a0();
M2C_UNK FUN_002b5ef0();
M2C_UNK FUN_002e3250();
M2C_UNK FUN_002e3300();
M2C_UNK FUN_002f9540();
M2C_UNK FUN_003101f0();
M2C_UNK collect_render_node_graph();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_record();

void FUN_0027e120(u8 *arg0) {
    s32 temp_a0;
    s32 temp_a0_10;
    s32 temp_a0_11;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a0_5;
    s32 temp_a0_6;
    s32 temp_a0_7;
    u8 temp_v0;
    u8 *temp_a0_8;
    u8 *temp_a0_9;
    u8 *temp_s0;

    temp_s0 = M2C_FIELD(arg0, u8 **, 0x30);
    temp_a0 = M2C_FIELD(temp_s0, s32 *, 0x38);
    if (temp_a0 != 0) {
        collect_render_node_graph(temp_a0, 1);
    }
    temp_a0_2 = M2C_FIELD(temp_s0, s32 *, 0x3C);
    if (temp_a0_2 != 0) {
        collect_render_node_graph(temp_a0_2, 1);
    }
    temp_a0_3 = M2C_FIELD(temp_s0, s32 *, 0x40);
    if (temp_a0_3 != 0) {
        collect_render_node_graph(temp_a0_3, 1);
    }
    temp_a0_4 = M2C_FIELD(temp_s0, s32 *, 0x44);
    if (temp_a0_4 != 0) {
        collect_render_node_graph(temp_a0_4, 1);
    }
    temp_a0_5 = M2C_FIELD(temp_s0, s32 *, 0x48);
    if (temp_a0_5 != 0) {
        collect_render_node_graph(temp_a0_5, 1);
    }
    temp_a0_6 = M2C_FIELD(temp_s0, s32 *, 0x4C);
    if (temp_a0_6 != 0) {
        collect_render_node_graph(temp_a0_6, 1);
    }
    temp_a0_7 = M2C_FIELD(temp_s0, s32 *, 0x50);
    if (temp_a0_7 != 0) {
        collect_render_node_graph(temp_a0_7, 1);
    }
    FUN_002f9540(M2C_FIELD(temp_s0, s32 *, 0x28));
    temp_a0_8 = M2C_FIELD(temp_s0, u8 **, 0x2C);
    if (temp_a0_8 != NULL) {
        retire_tcb_record(temp_a0_8);
    }
    temp_a0_9 = M2C_FIELD(temp_s0, u8 **, 0x30);
    if (temp_a0_9 != NULL) {
        retire_tcb_record(temp_a0_9);
    }
    temp_v0 = M2C_FIELD(temp_s0, u8 *, 0xA);
    switch (temp_v0) {
    case 0:
    case 1:
    case 6:
        break;
    case 2:
    case 3:
    case 4:
        temp_a0_10 = M2C_FIELD(temp_s0, s32 *, 0x34);
        if (temp_a0_10 != 0) {
            FUN_002829a0(temp_a0_10);
        }
        FUN_002828f0();
        break;
    case 5:
        temp_a0_11 = M2C_FIELD(temp_s0, s32 *, 0x34);
        if (temp_a0_11 != 0) {
            FUN_002e3300(temp_a0_11);
        }
        FUN_002e3250();
        break;
    case 7:
        FUN_003101f0();
        break;
    }
    release_pool_block(temp_s0);
    retire_tcb_record(arg0);
    FUN_002b5ef0();
}
