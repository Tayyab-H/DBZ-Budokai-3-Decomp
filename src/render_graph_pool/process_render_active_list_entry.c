#include "m2c_prelude.h"

M2C_UNK collect_render_node_graph();
extern s32 D_004706F4;
extern s32 D_004706FC;
extern s32 D_00470700;

void process_render_active_list_entry(u8 *arg0) {
    s32 temp_a0;

    collect_render_node_graph(M2C_FIELD(arg0, s32 *, 0x18), 1);
    M2C_FIELD(M2C_FIELD(arg0, u8 **, 0x10), u8 **, 0x14) = (u8 *) M2C_FIELD(arg0, u8 **, 0x14);
    M2C_FIELD(M2C_FIELD(arg0, u8 **, 0x14), u8 **, 0x10) = (u8 *) M2C_FIELD(arg0, u8 **, 0x10);
    *(s32 *)(D_004706F4 + (D_004706FC * 4)) = (int) (arg0);
    temp_a0 = D_004706FC + 1;
    D_004706FC = temp_a0;
    if (temp_a0 == D_00470700) {
        D_004706FC = 0;
    }
}
