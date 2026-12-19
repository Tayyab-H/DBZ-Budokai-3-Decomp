#include "m2c_prelude.h"

#include "progress_menu_task.h"
typedef struct {
    u8 prefix[0x1C];
    void **timelines;
} MenuRenderResources;

extern u8 *volatile D_00470808;
extern f32 D_004703BC;
extern f32 D_004E0618[];
extern s8 D_00452FB0[2][28];
extern u32 D_00452FF0[2][28];

extern void FUN_00274120(void);
extern u32 query_render_animation_mask(void *, f32);
extern u32 advance_pseudorandom_state(s32);
extern s32 FUN_0026d510(void);
extern void FUN_0026d530(s32, s32);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, char);
extern s32 request_audio_resource_on_route(s32, u32, s32);
extern void FUN_002759f0(MenuTask *);

#define WORD(record, offset) M2C_FIELD(record, s32 *, offset)
#define ADVANCE(counter) ((counter) = (s32)((u32)(counter) + 1u))

void FUN_00276610(MenuTask *task)
{
    u8 *scene;
    MenuRenderResources *render;
    u8 *record;
    u8 *next_record;
    u32 mask;
    u32 slot;
    u32 audio_id;

    scene = D_00470808;
    ADVANCE(WORD(scene, 0x1D4));
    scene = D_00470808;
    ADVANCE(WORD(scene, 0x204));
    scene = D_00470808;
    ADVANCE(WORD(scene, 0x234));
    scene = D_00470808;
    ADVANCE(WORD(scene, 0x264));
    scene = D_00470808;
    ADVANCE(WORD(scene, 0x294));
    scene = D_00470808;
    ADVANCE(WORD(scene, 0x2C4));
    scene = D_00470808;
    ADVANCE(WORD(scene, 0x3B4));
    FUN_00274120();

    mask = ~0u;
    scene = D_00470808;
    render = M2C_FIELD(scene, MenuRenderResources **, 0x28);
    mask &= query_render_animation_mask(render->timelines[WORD(scene, 0x1CC)],
                                        (f32)WORD(scene, 0x1D4) * D_004703BC);
    scene = D_00470808;
    mask &= query_render_animation_mask(render->timelines[WORD(scene, 0x22C)],
                                        (f32)WORD(scene, 0x234) * D_004703BC);
    if (mask != 0xFF)
        return;

    slot = advance_pseudorandom_state(0x20) & 3u;
    record = D_00470808 + 0x1FC;
    WORD(record, 0x10) = D_00452FB0[(u8)FUN_0026d510()][slot];
    FUN_0026d530(1, 0);
    audio_id = D_00452FF0[(u8)FUN_0026d510()][slot];
    set_audio_route_gain(1, D_004E0618[0]);
    set_audio_route_state(1, 0);
    request_audio_resource_on_route(1, audio_id | 0x20000u, 0);

    scene = D_00470808;
    WORD(scene, 0x25C) = 0x2D;
    WORD(scene, 0x268) = 0;
    WORD(scene, 0x264) = 10000;
    scene = D_00470808;
    WORD(scene, 0x298) = 0;
    next_record = scene + 0x28C;
    if (WORD(D_00470808, 0x6C) > 4) {
        WORD(next_record, 0) = 0x2C;
        WORD(next_record, 8) = 0;
    } else {
        WORD(next_record, 0) = 0x2E;
        WORD(next_record, 8) = 10000;
    }

    task->step.menu = FUN_002759f0 == (MenuStep)0 ? (MenuStep)0 : FUN_002759f0;
}
