#include "m2c_prelude.h"
typedef struct Obj_0030D140_a0 Obj_0030D140_a0;
typedef struct Obj_0030D140_a0_30 Obj_0030D140_a0_30;
typedef struct RenderNode RenderNode;

/* 0x34 bytes; used by 3 functions; e.g. arg:0030D140:arg0, arg:0030D290:arg0, arg:0030D300:arg0 */
struct Obj_0030D140_a0 {
    u8 pad_0[0x1c];
    s8 * unk_1C; /* 0x1c */
    u8 pad_20[0x10];
    Obj_0030D140_a0_30 * unk_30; /* 0x30 */
};
typedef char dbz_size_check_Obj_0030D140_a0[1 - 2 * (sizeof(Obj_0030D140_a0) != 0x34)];

/* 0x68 bytes; used by 3 functions; e.g. arg:0030D140:arg0>0x30, arg:0030D290:arg0>0x30, arg:0030D300:arg0>0x30 */
struct Obj_0030D140_a0_30 {
    s16 unk_0; /* 0x0 */
    s16 unk_2; /* 0x2 */
    s16 unk_4; /* 0x4 */
    u8 pad_6[0x5];
    s8 unk_B; /* 0xb */
    u8 pad_C[0x10];
    s32 unk_1C; /* 0x1c */
    u8 pad_20[0x3c];
    RenderNode * unk_5C; /* 0x5c */
    RenderNode * unk_60; /* 0x60 */
    s32 unk_64; /* 0x64 */
};
typedef char dbz_size_check_Obj_0030D140_a0_30[1 - 2 * (sizeof(Obj_0030D140_a0_30) != 0x68)];


M2C_UNK collect_render_node_graph();
extern void FUN_0030c8f0();

void FUN_0030d290(Obj_0030D140_a0 *arg0) {
    Obj_0030D140_a0_30 *temp_s0;
    s32 temp_a0;
    s8 *var_v1;

    temp_s0 = arg0->unk_30;
    temp_s0->unk_0 = 5;
    temp_a0 = temp_s0->unk_64;
    if (temp_a0 != 0) {
        collect_render_node_graph(temp_a0, 1);
        temp_s0->unk_64 = 0;
    }
    var_v1 = &FUN_0030c8f0;
    arg0->unk_1C = var_v1 == NULL ? NULL : var_v1;
}
