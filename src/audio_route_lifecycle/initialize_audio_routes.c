#include "common.h"
typedef struct { s16 channels; u16 sample_rate; } RouteSetup;
typedef struct { s32 object; s32 state; u32 gain; s32 pending; } AudioRoute;
extern s32 ADXT_Create(s32,void *,s32);
extern void *calloc_00124940(u32,u32);
extern u32 D_00470200;
extern s8 D_00470204;
extern AudioRoute *D_0047020C;
extern void **D_00470210;
extern u8 *D_00470214;
extern u8 *D_00470218;
extern s32 D_0047021C;
void initialize_audio_routes(s32 count,s32 blocks,const RouteSetup *config)
{
    s32 i,size;
    AudioRoute *route;
    D_00470200=0x3f800000;
    D_00470204=count;
    D_0047021C=count;
    D_0047020C=calloc_00124940(0x40,count*16);
    D_00470214=calloc_00124940(0x40,count);
    D_00470218=calloc_00124940(0x40,count);
    D_00470210=calloc_00124940(0x40,count*4);
    i=0;
    route=D_0047020C;
    while(i<D_00470204) {
        s32 rate=config[i].sample_rate/1000;
        s32 bytes=config[i].channels*25000;
        s32 padded=(blocks+1)*((rate*bytes)/44)+2048;
        s32 adjusted=(padded/2048)*2048+0x24;
        s32 channel_bytes=config[i].channels*0x40c0;
        size=channel_bytes+adjusted+0x40;
        D_00470210[i]=calloc_00124940(0x40,size);
        route->object=ADXT_Create(config[i].channels,D_00470210[i],size);
        route->state=0;
        route->gain=0x3f800000;
        route->pending=0;
        D_00470214[i]=i;
        D_00470218[i]=1;
        i++;
        route++;
    }
}
