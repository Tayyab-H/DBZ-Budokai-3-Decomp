#include "m2c_prelude.h"

s32 enqueue_dma_transfer(u32,u32,u32,u32,u64,u32,u32,u32);
s32 pop_vu_register_states(u32);
void process_indexed_transform_resource_table(s32, u8 **, u8 **, volatile s32 *, s32 *);
void process_transform_resource_node(s32, u8 **, volatile s32 *, s32 *);
s32 push_vu_register_state(const void *);
void save_vu_matrix_and_load_optional(const void *);
extern M2C_UNK D_00459390[];

void process_resource_transform_object(u8 *arg0)
{
    u8 *sp2C;
    volatile s32 sp28;
    s32 sp24;
    u8 *sp20;
    sp28 = 0;
    sp24 = 0;
    push_vu_register_state(0);
    save_vu_matrix_and_load_optional(&(*D_00459390));
    /* VU0 macro code */
asm {
vmove.xyzw vf1, vf28
vmove.xyzw vf2, vf29
vmove.xyzw vf3, vf30
vmove.xyzw vf4, vf31
vmove.xyzw vf28, vf24
vmove.xyzw vf29, vf25
vmove.xyzw vf30, vf26
vmove.xyzw vf31, vf27
vmove.xyzw vf24, vf1
vmove.xyzw vf25, vf2
vmove.xyzw vf26, vf3
vmove.xyzw vf27, vf4
}
    sp2C = arg0 + 8;
    if (*(u8 * volatile *)arg0 != 0) {
        s32 resource = *(s32 *)(**(u8 ** volatile *)arg0 + 0x14);
        sp20 = *(u8 * volatile *)arg0 + 8;
        process_indexed_transform_resource_table(resource, &sp20, &sp2C, &sp28, &sp24);
    } else {
        process_transform_resource_node(*(s32 *)(*(u8 **)(arg0 + 4) + 0x14), &sp2C, &sp28, &sp24);
    }
    pop_vu_register_states(1);
    if (sp28 != 0) {
        enqueue_dma_transfer(0, 1, 1, 1, (u64)(u32)sp28 & 0x0FFFFFFF, 0, 0, 0);
    }
}
