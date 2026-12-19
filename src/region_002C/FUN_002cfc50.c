#include "m2c_prelude.h"

typedef struct RenderParams {
    s32 unk0;
    s16 x, y, z, w;
    u32 a, b;
} RenderParams;
extern RenderParams D_00456A60;
extern f32 D_0047040C, D_00470410, D_0047042C, D_00470430;
extern u32 D_00470494;
void FUN_001303e0(RenderParams *, const f32 *);
u32 FUN_001308a0(u32, u32, u32, const void *);
s32 enqueue_dma_transfer(u32,u32,u32,u32,u32,u32,u32,u32);
s32 update_render_state_token_pair(s32,s32);
void queue_zbuf_register_update(s32,s32);
typedef struct { f32 x, y, z, w; } Vec4;
void FUN_002cf910(const Vec4 *, f32, f32);

void FUN_002cfc50(void) {
    RenderParams params = D_00456A60;
    u32 token;
    s32 state;
    params.b = params.a = D_00470494 >> 13;
    params.x = (s16)D_0047040C;
    params.y = (s16)D_00470410;
    params.z = (s16)D_0047042C;
    params.w = (s16)D_00470430;
    FUN_001303e0(&params, 0);
    token = FUN_001308a0(0,0,1,0);
    FUN_001303e0(0,0);
    enqueue_dma_transfer(0,1,1,0,0,token & 0x0FFFFFFFu,6,0);
    state = update_render_state_token_pair(2,0x30000);
    queue_zbuf_register_update(2,1);
    FUN_002cf910(0,0.0f,0.0f);
    update_render_state_token_pair(2,state);
}
