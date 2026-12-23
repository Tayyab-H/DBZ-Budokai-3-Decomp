#include "m2c_prelude.h"

typedef struct {
    f32 x, y, z, w;
} OverlayVector __attribute__((aligned(16)));
typedef struct {
    s32 slot;
    u8 before_ready_frames[8];
    s32 ready_frames;
} OverlayMovie;
typedef struct {
    u8 prefix[0x30];
    u64 texture;
    u8 tail[0xD0];
} SofdecRenderSlot;

extern const OverlayVector D_004590D0, D_004590E0, D_004590F0;
extern SofdecRenderSlot D_0047E0A0[];

extern s32 build_sofdec_frame_transfer_packet(s32);
extern void FUN_00136870(s32, u32, const f32 *, s32, u64, u64);
extern f32 FUN_0012e700(s32);
extern f32 FUN_0012e750(s32);
extern void emit_transformed_render_vertex(const OverlayVector *, const OverlayVector *, const OverlayVector *);
extern void flush_render_packet_batch(void);
extern void prepare_dual_context_records(s32);

void FUN_0030dc70(OverlayMovie *movie)
{
    s32 status = build_sofdec_frame_transfer_packet(movie->slot);
    if (status == -1 || status == 0)
        return;

    switch (status) {
    case 1:
        if (movie->ready_frames < 2) {
            ++movie->ready_frames;
            return;
        }
        break;
    case 2:
        if (movie->ready_frames <= 0)
            return;
        if (movie->ready_frames == 1) {
            movie->ready_frames = 2;
            return;
        }
        break;
    }

    {
        OverlayVector position;
        OverlayVector st;
        OverlayVector tint;
        s32 begin, end;
        s32 sector = 0, phase = 0;
        f32 *height = &position.y;
        f32 *depth = &position.z;
        f32 *texture_y = &st.y;
        f32 *opacity = &tint.w;
        position = D_004590D0;
        st = D_004590E0;
        tint = D_004590F0;
        do {
            FUN_00136870(1, 0x40100C36, 0, -1, 0x44, D_0047E0A0[movie->slot].texture);
            begin = (s32)((f32)phase / 32.0f);
            end = (s32)((f32)((sector + 1) << 16) / 32.0f);
            position.x = 300.0f;
            *height = 133.0f;
            *depth = 3000.0f;
            st.x = 112.0f;
            *texture_y = 112.0f;
            *opacity = 1.0f;
            emit_transformed_render_vertex(&position, &tint, &st);
            position.x = 300.0f + (80.0f * FUN_0012e750(end));
            *height = 133.0f + (80.0f * FUN_0012e700(end));
            st.x = 112.0f + (78.490570068359375f * FUN_0012e750(end));
            *texture_y = 112.0f + (78.490570068359375f * FUN_0012e700(end));
            *opacity = 1.0f;
            emit_transformed_render_vertex(&position, &tint, &st);
            position.x = 300.0f + (80.0f * FUN_0012e750(begin));
            *height = 133.0f + (80.0f * FUN_0012e700(begin));
            st.x = 112.0f + (78.490570068359375f * FUN_0012e750(begin));
            *texture_y = 112.0f + (78.490570068359375f * FUN_0012e700(begin));
            emit_transformed_render_vertex(&position, &tint, &st);
            position.x = 300.0f + (106.0f * FUN_0012e750(end));
            *height = 133.0f + (106.0f * FUN_0012e700(end));
            st.x = 112.0f + (104.0f * FUN_0012e750(end));
            *texture_y = 112.0f + (104.0f * FUN_0012e700(end));
            *opacity = 1.0f;
            emit_transformed_render_vertex(&position, &tint, &st);
            position.x = 300.0f + (106.0f * FUN_0012e750(begin));
            *height = 133.0f + (106.0f * FUN_0012e700(begin));
            st.x = 112.0f + (104.0f * FUN_0012e750(begin));
            *texture_y = 112.0f + (104.0f * FUN_0012e700(begin));
            emit_transformed_render_vertex(&position, &tint, &st);
            flush_render_packet_batch();
            ++sector;
            phase += 0x10000;
        } while (sector < 32);
    }
    prepare_dual_context_records(2);
}
