#include "m2c_prelude.h"

typedef struct {
    f32 x, y, z, w;
} FrameVector;

typedef struct {
    f32 values[4];
} FrameCoordinates;

typedef struct {
    u8 leading[0x0C];
    s32 slot;
    s32 ready_frames;
} FrameTask;

typedef struct {
    u8 leading[0x20];
    s32 width;
    s32 height;
    u8 header_tail[8];
    u64 texture;
    u8 trailing[0xD0];
} SofdecRenderSlot;

extern const FrameVector D_00456EB0;
extern const FrameCoordinates D_00456EC0;
extern const FrameVector D_00456ED0;
extern f32 D_0047042C;
extern f32 D_00470430;
extern SofdecRenderSlot D_0047E0A0[];
extern s32 build_sofdec_frame_transfer_packet(s32);
extern void FUN_00136e80(u32, const void *, s32, u64, u64);
extern void append_vu_render_record(const void *, const f32 *);
extern void flush_render_packet_batch(void);
extern void prepare_dual_context_records(u32);

void FUN_002e7400(void *payload, f32 intensity)
{
    FrameTask *task = payload;
    FrameVector position __attribute__((aligned(16))) = D_00456EB0;
    FrameCoordinates coordinates __attribute__((aligned(16))) = D_00456EC0;
    FrameVector color __attribute__((aligned(16))) = D_00456ED0;
    s32 status;
    color.x = intensity;
    color.y = intensity;
    color.z = intensity;
    status = build_sofdec_frame_transfer_packet(task->slot);

    if (status == -1 || status == 0)
        return;

    switch (status) {
    case 1:
        if (task->ready_frames < 2) {
            task->ready_frames++;
            return;
        }
        break;
    case 2:
        if (task->ready_frames <= 0)
            return;
        if (task->ready_frames == 1) {
            task->ready_frames = 2;
            return;
        }
        break;
    }

    FUN_00136e80(0x40000620, &color, -1, 0x44, D_0047E0A0[task->slot].texture);
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    position.w = 1.0f;
    coordinates.values[0] = 0.0f;
    coordinates.values[1] = 0.0f;
    coordinates.values[2] = 1.0f;
    coordinates.values[3] = 1.0f;
    append_vu_render_record(&position, coordinates.values);

    position.x = D_0047042C;
    position.y = D_00470430;
    coordinates.values[0] = (f32)D_0047E0A0[task->slot].width;
    coordinates.values[1] = (f32)D_0047E0A0[task->slot].height;
    append_vu_render_record(&position, coordinates.values);
    flush_render_packet_batch();
    prepare_dual_context_records(2);
}
