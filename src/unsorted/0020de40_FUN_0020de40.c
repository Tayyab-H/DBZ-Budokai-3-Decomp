#include "m2c_prelude.h"
#include <stddef.h>

typedef struct {
    u32 words[4];
    f32 scale;
} RenderSetup;

typedef struct {
    u8 leading[0x30];
    f32 color[4];
    u8 rest[0x2100];
} EffectSlot;

typedef char slot_layout[(sizeof(EffectSlot) == 0x2140 &&
    offsetof(EffectSlot, color) == 0x30) ? 1 : -1];

extern const RenderSetup D_0044BA00;
extern u32 D_0046FD5C;
extern u8 *D_0046FDCC, *D_00470570;
extern EffectSlot D_00568C90[];
extern void *FUN_001308a0(s32, s32, s32, const u64 *);
extern void FUN_001303e0(void *, u32);
extern void FUN_00145860(s32, u32, s32);
extern void fill_default_view_projection_parameters(f32 *);
extern void configure_view_projection_state(void *, f32, f32);
extern void queue_gs_scissor_rect(const f32 *, u32);
extern void queue_zbuf_register_update(u32, u32);
extern s32 update_render_state_token_pair(s32, u32);
extern s32 enqueue_dma_transfer(u32, u32, u32, u32, u32, u32, u32, u32);
extern void FUN_00136e80(u32, const f32 *, s32, s64, u64);
extern void append_vu_render_record(const f32 *, const f32 *);
extern void flush_render_packet_batch(void);
extern u32 *copy_render_resource_units(u32 *, const u32 *, u32);
extern void transform_four_vectors_with_two_global_matrices(const void *);

void FUN_0020de40(s32 slot, s32 phase)
{
    f32 view[24] __attribute__((aligned(16)));
    RenderSetup setup __attribute__((aligned(16)));
    f32 position[4] __attribute__((aligned(16)));
    f32 uv[4] __attribute__((aligned(16)));
    u64 packet;
    void *tag;
    u8 *destination = D_0046FDCC;
    s32 previous;

    setup = D_0044BA00;
    setup.words[3] = (D_0046FD5C >> 5) + 0x20;
    tag = FUN_001308a0(0, 1, 0, 0);
    FUN_00145860(0, D_0046FD5C, 0x400);
    FUN_001303e0(&setup, 0);
    fill_default_view_projection_parameters(view);
    configure_view_projection_state(view, 0.0f, 0.0f);
    queue_gs_scissor_rect(0, 0);
    queue_zbuf_register_update(0, 1);
    previous = update_render_state_token_pair(0, 0x30002);
    enqueue_dma_transfer(0, 1, 1, 0, 0, (u32)tag & 0x0FFFFFFF, 6, 0);
    FUN_00136e80(0x40000124, D_00568C90[slot].color, -1, 0x44, 5);
    position[0] = 0.0f;
    position[1] = 0.0f;
    position[2] = 0.0f;
    position[3] = 1.0f;
    uv[0] = 0.0f;
    uv[1] = 0.0f;
    uv[2] = 1.0f;
    uv[3] = 1.0f;
    append_vu_render_record(position, uv);
    position[0] = 256.0f;
    position[1] = 256.0f;
    uv[0] = 512.0f;
    uv[1] = 448.0f;
    append_vu_render_record(position, uv);
    flush_render_packet_batch();
    packet = 0x0000008000000080ULL;
    copy_render_resource_units((u32 *)destination, FUN_001308a0(0, 1, 0, &packet), 6);
    queue_zbuf_register_update(0, 0);
    update_render_state_token_pair(0, previous);
    FUN_001303e0(0, 0);
    configure_view_projection_state(D_00470570, 0.0f, 0.0f);
    transform_four_vectors_with_two_global_matrices(D_00470570 + 0x60);
    queue_gs_scissor_rect(0, 0);
}
