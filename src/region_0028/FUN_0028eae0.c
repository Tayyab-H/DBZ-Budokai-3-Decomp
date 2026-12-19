#include "m2c_prelude.h"

M2C_UNK flush_render_queue_records();
M2C_UNK queue_zbuf_register_update();

void FUN_0028eae0(void) {
    queue_zbuf_register_update(2, 1);
    flush_render_queue_records();
    queue_zbuf_register_update(2, 0);
}
