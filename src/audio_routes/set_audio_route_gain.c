#include "m2c_prelude.h"

typedef struct AudioRoute {
    s32 handle;
    s32 unk4;
    f32 gain;
    s32 volume;
} AudioRoute;

extern f32 MEM_CopySq4_0011f698(f32);
extern void adxt_set_out_vol(s32, s32);
extern f32 D_00470200;
extern s8 D_00470204;
extern AudioRoute *D_0047020C;

void set_audio_route_gain(s32 arg0, f32 fparg0)
{
    s32 volume;
    s32 i;
    AudioRoute *route;
    f32 gain = D_00470200 * fparg0;
    if (gain <= 0.0001f) {
        volume = -999;
    } else {
        volume = (s32)(200.0f * MEM_CopySq4_0011f698(gain));
    }
    if (arg0 != -1) {
        route = D_0047020C + arg0;
        if (volume != route->volume) {
            adxt_set_out_vol(route->handle, volume);
            route->volume = volume;
        }
        route->gain = fparg0;
    } else {
        i = 0;
        route = D_0047020C;
        while (i < D_00470204) {
            if (volume != route->volume) {
                adxt_set_out_vol(route->handle, volume);
                route->volume = volume;
            }
            route->gain = fparg0;
            i++;
            route++;
        }
    }
}
