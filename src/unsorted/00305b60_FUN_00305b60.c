#include "m2c_prelude.h"

typedef struct AudioSettings {
    u8 pad[0x34];
    f32 route0;
    f32 master;
    f32 routes;
} AudioSettings;

extern AudioSettings D_004E05DC;
extern s32 D_00470980;

extern s32 FUN_00144a40(s32, s32, f32);
extern void FUN_002a9080(s32);
extern void cleanup_audio_routes(s32);
extern void set_audio_route_gain(s32, f32);
extern void release_pool_block(u8 *);

void FUN_00305b60(s32 *slot)
{
    AudioSettings *settings;
    FUN_00144a40(-1, 0, (settings = &D_004E05DC)->master);
    set_audio_route_gain(0, settings->route0);
    set_audio_route_gain(1, settings->routes);
    set_audio_route_gain(2, settings->routes);
    set_audio_route_gain(3, settings->routes);
    cleanup_audio_routes(0);
    cleanup_audio_routes(1);
    cleanup_audio_routes(2);
    cleanup_audio_routes(3);
    if (D_00470980 != 0) {
        release_pool_block((u8 *)D_00470980);
        D_00470980 = 0;
    }
    FUN_002a9080(*slot);
}
