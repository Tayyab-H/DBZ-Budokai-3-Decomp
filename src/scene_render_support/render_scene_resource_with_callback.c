#include "m2c_prelude.h"

M2C_UNK queue_zbuf_register_update();
M2C_UNK render_scene_resource_payload();
M2C_UNK run_scene_resource_dma_pass();

void render_scene_resource_with_callback(s32 arg0, s32 arg1)
{
    if (!arg0 || !arg1) return;
    queue_zbuf_register_update(0, 1);
    render_scene_resource_payload(arg0);
    run_scene_resource_dma_pass(arg0, arg1);
    queue_zbuf_register_update(0, 0);
}
