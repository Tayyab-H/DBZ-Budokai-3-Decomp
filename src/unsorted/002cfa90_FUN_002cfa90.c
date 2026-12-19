#include "m2c_prelude.h"

typedef struct RenderParams {
    s32 unk0;
    s16 x, y, z, w;
    u32 a, b;
} RenderParams;
typedef struct tcb_record tcb_record;
typedef struct { f32 x, y, z, w; } Vec4;

extern const RenderParams D_00456A80;
extern f32 D_0047040C, D_00470410, D_0047042C, D_00470430;
extern s32 D_0047041C;
extern u32 D_00470420, D_00470494;
void FUN_001303e0(RenderParams *, const f32 *);
u8 *FUN_00130ae0(s32, s32, s32, s64 *);
void FUN_00133b50(const f32 *, s32);
void FUN_002cf910(const Vec4 *, f32, f32);
s32 enqueue_dma_transfer(u32, u32, u32, u32, u32, u32, u32, u32);
s32 update_render_state_token_pair(s32, u32);
void queue_zbuf_register_update(u32, u32);
struct TaskRecord;
void retire_tcb_record(struct TaskRecord *);

void FUN_002cfa90(tcb_record *task)
{
    u32 *remaining = (u32 *)((u8 *)task + 0x30);
    s32 count = (s32)*remaining;
    if (count > 0) {
        *remaining = (u32)(count - 1);
    } else {
        RenderParams params = D_00456A80;
        u8 *packet;
        s32 state;
        params.b = params.a = D_00470494 >> 13;
        params.x = (s16)D_0047040C;
        params.y = (s16)D_00470410;
        params.z = (s16)D_0047042C;
        params.w = (s16)D_00470430;
        FUN_00133b50(0, 0);
        packet = FUN_00130ae0(0, 0, 1, 0);
        FUN_001303e0(&params, 0);
        state = update_render_state_token_pair(2, 0x30000);
        queue_zbuf_register_update(2, 1);
        enqueue_dma_transfer(0, 1, 1, 0, 0, (u32)packet & 0x0FFFFFFFu, 6, 0);
        FUN_002cf910(0, (f32)(u32)D_0047041C, (f32)D_00470420);
        queue_zbuf_register_update(2, 0);
        update_render_state_token_pair(2, state);
        FUN_001303e0(0, 0);
        retire_tcb_record((struct TaskRecord *)task);
    }
}
