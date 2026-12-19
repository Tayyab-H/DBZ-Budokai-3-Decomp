#include "m2c_prelude.h"

M2C_UNK FUN_00224f90();
s32 FUN_00225380();
M2C_UNK FUN_0023a7a0();
M2C_UNK FUN_002401a0();
M2C_UNK FUN_00259fe0();
M2C_UNK FUN_002cd810();
M2C_UNK FUN_002e9770();
M2C_UNK collect_render_node_graph();
M2C_UNK retire_tcb_records_by_masks();
extern u8 *D_0046FDFC;
extern s32 D_0047068C;

void FUN_0021ca20(void) {
    u8 *temp_s0;

    temp_s0 = D_0046FDFC;
    M2C_FIELD(temp_s0, s32 *, 0xE30) = 0;
    M2C_FIELD(temp_s0, s32 *, 0xDF8) = 0;
    if (FUN_00225380() == -1) {
        FUN_00224f90();
        M2C_FIELD(temp_s0, s16 *, 0xE44) = 0;
    }
    FUN_0023a7a0();
    M2C_FIELD(temp_s0, s32 *, 0xEE0) = 0;
    M2C_FIELD(temp_s0, s32 *, 0xEE4) = 0;
    M2C_FIELD(temp_s0, s32 *, 0xEE8) = 0;
    M2C_FIELD(temp_s0, s32 *, 0xEEC) = 0;
    M2C_FIELD(temp_s0, s32 *, 0xEF0) = 0;
    if (D_0047068C != 0) {
        collect_render_node_graph(D_0047068C, 1);
        D_0047068C = 0;
    }
    FUN_002401a0();
    FUN_00259fe0();
    FUN_002cd810();
    FUN_002e9770();
    retire_tcb_records_by_masks(0x1000, 0x02000000, 0);
}
