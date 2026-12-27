#include "m2c_prelude.h"
typedef struct tcb_record tcb_record;
struct tcb_record { u8 pad[0x1C]; void (*frame_callback)(tcb_record *); };
typedef struct GalleryState {u8 pad[0xD0]; s32 movie_slot,movie_state;} GalleryState;
typedef struct PadButtons {u16 buttons;u8 pad[0xB6];} PadButtons;
typedef struct SofdecWidth {s32 value;u8 pad[0x104];} SofdecWidth;
typedef struct SofdecPacket {u64 value;u8 pad[0x100];} SofdecPacket;
extern PadButtons D_00492FCE[];
extern s8 D_004B4B63[];
extern GalleryState *D_004708BC;
extern f32 D_004E0610[],D_0047042C,D_00470430;
extern SofdecWidth D_0047E0C0[],D_0047E0C4[];
extern SofdecPacket D_0047E0D0[];
extern void FUN_0029b550(tcb_record *);
extern s32 is_sofdec_playback_inactive_or_complete(s32);
extern void stop_sofdec_playback_slot(s32);
extern void destroy_sofdec_playback_slot(s32);
extern void prepare_dual_context_records(s32);
extern void set_audio_route_gain(s32,f32);
extern s32 request_audio_resource_on_route(s32,s32,s32);
extern s32 build_sofdec_frame_transfer_packet(s32);
extern void FUN_00136e80(u32,const void *,s32,u64,u64);
extern void append_vu_render_record(const f32 *,const f32 *);
extern void flush_render_packet_batch(void);
static inline void end_movie(tcb_record *task) {
    stop_sofdec_playback_slot(D_004708BC->movie_slot);
    destroy_sofdec_playback_slot(D_004708BC->movie_slot);
    D_004708BC->movie_slot=-1;
    prepare_dual_context_records(2);
    set_audio_route_gain(0,D_004E0610[0]);
    request_audio_resource_on_route(0,0x2106F,0);
    task->frame_callback=FUN_0029b550==0?0:FUN_0029b550;
}
void FUN_0029b290(tcb_record *task)
{
    f32 second[4],first[4];
    s32 port=D_004B4B63[0];
    u32 buttons=D_00492FCE[port].buttons;
    if(is_sofdec_playback_inactive_or_complete(D_004708BC->movie_slot)) {
        end_movie(task);
        return;
    }
    if(buttons&0x1000) {
        end_movie(task);
        return;
    }
    switch(build_sofdec_frame_transfer_packet(D_004708BC->movie_slot)) {
    case -1:
    case 0:
        return;
    case 1:
        if(D_004708BC->movie_state==0) {D_004708BC->movie_state=1;return;}
        break;
    case 2:
        if(D_004708BC->movie_state==1) {D_004708BC->movie_state=2;return;}
        break;
    }
    FUN_00136e80(0x40000420,0,-1,0x44,D_0047E0D0[D_004708BC->movie_slot].value);
    second[0]=0.0f; second[1]=0.0f; second[2]=0.0f; second[3]=1.0f;
    first[0]=0.0f; first[1]=0.0f; first[2]=1.0f; first[3]=1.0f;
    append_vu_render_record(second,first);
    second[0]=D_0047042C;
    second[1]=D_00470430;
    first[0]=(f32)D_0047E0C0[D_004708BC->movie_slot].value;
    first[1]=(f32)D_0047E0C4[D_004708BC->movie_slot].value;
    append_vu_render_record(second,first);
    flush_render_packet_batch();
}
