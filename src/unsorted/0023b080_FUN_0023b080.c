#include "m2c_prelude.h"

/* The timeline builder and renderer share this 16-byte-aligned record. */
typedef union {
    u128 alignment;
    struct { u32 kind, flags; u8 body[0x58]; } render;
} RenderRecord;

typedef struct {
    u32 word00;
    void *record04;
    u32 word08;
    void *node0c;
    u8 bytes10[0x3C];
    void *record4c;
    u32 word50;
    void *descriptor54;
    void *descriptor58;
    u32 word5c;
    void *node60;
} TimelineSideSlot;

extern u8 *D_0046FDFC, *D_00470570;
extern u8 *D_00470704;
extern u32 D_00470708, D_0047070C, D_00470238;
extern u8 D_0058BF70[];
extern s32 FUN_0021c3d0(s32);
extern s32 FUN_0021c620(u32);
extern s32 FUN_0021c660(s32);
extern s32 FUN_0021c280(u32), FUN_0021c2a0(u32);
extern void FUN_0023b7d0(s32);
extern void FUN_0023c690(s32, s32, s32);
extern void FUN_0021bea0(void *, s32);
extern void set_resource_translation_context(u8 *, s32);
extern void push_render_state_record(s32);
extern void pop_render_state_record(void);
extern void build_render_record_from_timeline(void *, void *, f32);
extern void render_record_if_active(void *);
extern void collect_and_render_records_for_node(void *);
extern s32 push_vu_register_state(const void *);
extern s32 pop_vu_register_states(u32);
extern void initialize_identity_matrix(void *);
extern void transform_four_vectors_with_two_global_matrices(const void *);
extern void set_descriptor_context_pointer(void *);
extern void FUN_00209d20(const void *);
extern void dispatch_descriptor_record_phase_callbacks(void *);
extern void FUN_00209c50(void);

/* Both modes perform the same temporary timeline-record pass. */
#define BUILD_SIDE_RECORD() do { \
    u8 *resource = *(u8 **)(runtime + 0xE84); \
    D_00470704 = resource; \
    D_0047070C = 0x04010000; \
    D_00470708 = 0; \
    set_resource_translation_context(resource, 0x04010000); \
    D_00470238 = 0; \
    push_render_state_record(0); \
    build_render_record_from_timeline((*(void ***)(*(u8 **)(runtime + 0xE88) + 0x1C))[side + 2], &record, 0.0f); \
    pop_render_state_record(); \
    record.render.flags |= 0x18; \
    render_record_if_active(&record); \
    FUN_0023c690(side, *(s32 *)(values + 0x10), *(s32 *)(values + 0x14)); \
    render_record_if_active(slot->record4c); \
} while (0)

void FUN_0023b080(s32 side)
{
    RenderRecord record;
    s32 group;
    u8 *runtime;
    u8 *record_input;
    u8 *values;
    TimelineSideSlot *slot;
    void *node, *context;
    u8 *texture;
    u32 flags, mode;
    group = FUN_0021c3d0(side);

    runtime = D_0046FDFC;
    slot = (TimelineSideSlot *)(D_0058BF70 + (u32)side * 0x64u + 0x210);
    record_input = (u8 *)(u32)FUN_0021c620(group);
    values = (u8 *)(u32)FUN_0021c660(group);
    flags = *(u32 *)record_input;
    mode = flags & 0x1C000;
    switch (mode) {
    case 0x4000:
    case 0x8000:
        FUN_0023b7d0(side);
        BUILD_SIDE_RECORD();
        node = slot->record04;
        if (node != 0 && (*(u32 *)record_input & 0x8000))
            render_record_if_active(node);
        if (FUN_0021c280(0x100000) && FUN_0021c2a0(0x80000000u)) {
            node = slot->node0c;
            if (node != 0) {
                FUN_0021bea0(node, 0x1A);
                collect_and_render_records_for_node(slot->node0c);
            }
        }
        break;
    case 0x10000:
        if (*(f32 *)(record_input + 0x24) < 40.0f) {
            FUN_0023b7d0(side);
            BUILD_SIDE_RECORD();
        }
        FUN_0021bea0(slot->node60, 0x18);
        collect_and_render_records_for_node(slot->node60);
        if (FUN_0021c280(0x100000) && FUN_0021c2a0(0x80000000u)) {
            node = slot->node0c;
            if (node != 0) {
                FUN_0021bea0(node, 0x1A);
                collect_and_render_records_for_node(slot->node0c);
            }
        }

        push_vu_register_state(0);
        initialize_identity_matrix(0);
        transform_four_vectors_with_two_global_matrices(0);
        context = *(void **)(runtime + 0xE80);
        if (context != 0)
            set_descriptor_context_pointer(context);
        texture = *(u8 **)(runtime + 0xE78);
        if (texture != 0)
            set_resource_translation_context(texture, 0x04002000);
        FUN_00209d20(0);
        node = slot->descriptor54;
        if (node != 0)
            dispatch_descriptor_record_phase_callbacks(node);
        node = slot->descriptor58;
        if (node != 0)
            dispatch_descriptor_record_phase_callbacks(node);
        transform_four_vectors_with_two_global_matrices(D_00470570 != 0 ? D_00470570 + 0x60 : 0);
        FUN_00209c50();
        pop_vu_register_states(1);
        break;
    }
}
