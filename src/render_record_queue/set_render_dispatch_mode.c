#include "m2c_prelude.h"

M2C_UNK flush_pending_render_dma_chain();
extern s32 D_00470288;

void set_render_dispatch_mode(s32 arg0) {
    flush_pending_render_dma_chain();
    D_00470288 = arg0;
}
