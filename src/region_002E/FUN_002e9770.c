#include "m2c_prelude.h"

M2C_UNK collect_render_node_graph();
M2C_UNK memset_001258f8();
M2C_UNK retire_tcb_record();
extern s32 D_005C9F10[];
extern s32 D_005C9F68[];
extern s32 D_005C9F6C[];

void FUN_002e9770(void) {
    if ((*D_005C9F10) != 0) {
        retire_tcb_record((*D_005C9F10));
    }
    if ((*D_005C9F68) != 0) {
        collect_render_node_graph((*D_005C9F68), 1);
    }
    if ((*D_005C9F6C) != 0) {
        collect_render_node_graph((*D_005C9F6C), 1);
    }
    memset_001258f8(&(*D_005C9F10), 0, 0x6C);
}
