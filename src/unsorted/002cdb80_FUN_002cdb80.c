#include "m2c_prelude.h"
void configure_view_projection_state(f32,f32,void *);
void dispatch_descriptor_record_phase_callbacks(void *);
s32 pop_vu_register_states(u32);
s32 push_vu_register_state(const void *);
void queue_zbuf_register_update(u32,u32);
void set_resource_translation_context(const void *,u32);
void transform_four_vectors_with_two_global_matrices(const void *);
extern s32 D_00470238;
extern u8 *D_00470570;
extern u8 D_0047CA40[];
typedef struct SceneDrawPayload { void *resource_header; void *descriptor; } SceneDrawPayload;
void FUN_002cdb80(u8 *arg0)
{
    SceneDrawPayload *payload;
    const u8 *matrix;
    D_00470238 = 0;
    payload = (SceneDrawPayload *)(arg0 + 0x30);
    set_resource_translation_context(payload->resource_header, 0x02003000u);
    push_vu_register_state(0);
    matrix = D_00470570 + 0x60;
    /* VU0 macro code */
asm volatile {
lqc2 vf28, 0(matrix)
lqc2 vf29, 0x10(matrix)
lqc2 vf30, 0x20(matrix)
lqc2 vf31, 0x30(matrix)
}
    configure_view_projection_state(0.0f, 0.0f, D_0047CA40);
    transform_four_vectors_with_two_global_matrices(0);
    pop_vu_register_states(1);
    queue_zbuf_register_update(2, 1);
    dispatch_descriptor_record_phase_callbacks(payload->descriptor);
    queue_zbuf_register_update(2, 0);
}
