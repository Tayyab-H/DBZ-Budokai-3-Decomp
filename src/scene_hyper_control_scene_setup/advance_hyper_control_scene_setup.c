#include "m2c_prelude.h"
typedef void (*SceneCallback)(u8 *);
typedef struct { u8 reserved00[0x1c]; SceneCallback callback; } Task;
typedef struct { u8 pad0[0x11e7]; s8 scene_bytes[8]; u8 pad1[0x11]; s32 value; } SceneCopy;
typedef struct { s32 unk; s8 bytes[8]; s32 value; u8 pad[0x30]; } StateData;
typedef struct { u8 pad[0x10]; s32 mode,enabled; u8 tail[0x18]; } Request;
extern u8 *D_00470910;
extern u8 *D_005AA604[],*D_005AA60C[];
extern s32 D_004708AC,D_005AA610[],D_005AA618[],D_005AA61C[],D_005AA628[],D_005AA630[],D_005AA63C[];
extern f32 D_0046FD80,D_005AA614[],D_004E0610[];
extern s32 D_00453D20[];
extern void FUN_00291bf0(void);
extern void FUN_00295300(u8 *);
extern void run_scene_hyper_control_controller(u8 *);
extern void FUN_0028eb40(void *,s32,SceneCallback,s32);
extern void FUN_002bd400(StateData *);
extern void FUN_002bd510(void);
extern void FUN_002bfc00(Request *);
extern void FUN_0029ae60(s32,s32,s8);
extern void FUN_0029aac0(s32,s32,s8);
extern void call_sif_rpc_operation_0x21(s32);
extern void call_sif_rpc_operation_0x14(s32);
extern void cleanup_audio_routes(s32);
extern void begin_fade_decrement_with_callbacks(s32,s32,s32);
extern void set_audio_route_gain(s32,f32);
extern void set_audio_route_state(s32,s32);
extern s32 request_audio_resource_on_route(s32,s32,s32);
void advance_hyper_control_scene_setup(Task *task)
{
    StateData data;
    Request request;
    SceneCallback callback;
    switch(*(s32 *)(D_00470910+0x27c)) {
    case 0:
    case 1:
        FUN_00291bf0();
    case 2:
        D_004708AC=0;
        return;
    case 3:
        if(!D_004708AC) {
            D_004708AC=1;
            call_sif_rpc_operation_0x21(-1);
            call_sif_rpc_operation_0x14(0);
            cleanup_audio_routes(-1);
            FUN_0028eb40(task,10,0,0);
            return;
        }
        FUN_002bd400(&data);
        { SceneCopy *dest=(SceneCopy *)D_005AA604[0];
        s8 *bytes=&data.bytes[1];
        dest->scene_bytes[0]=data.bytes[0];
        dest->scene_bytes[1]=bytes[0];
        dest->scene_bytes[2]=bytes[1];
        dest->scene_bytes[3]=bytes[2];
        dest->scene_bytes[4]=bytes[3];
        dest->scene_bytes[5]=bytes[4];
        dest->scene_bytes[6]=bytes[5];
        dest->scene_bytes[7]=bytes[6];
        dest->value=data.value;
        }
        FUN_002bd510();
        request.enabled=1;request.mode=2;
        FUN_002bfc00(&request);
        D_0046FD80=0.15f;
        begin_fade_decrement_with_callbacks(-1,0,0);
        set_audio_route_gain(0,D_004E0610[0]);
        set_audio_route_state(0,0);
        { u8 *current=D_005AA604[0]; s32 *table=D_00453D20; s32 index=*(s32 *)(current+0x11dc); request_audio_resource_on_route(0,table[index],0); }
        if(D_005AA63C[0]) {
            u8 *anim; s32 mode; f32 duration;
            D_005AA618[0]=0;
            anim=D_005AA60C[0];
            D_005AA610[0]=0x1000b;
            anim=*(u8 **)(anim+0x46c);
            mode=D_005AA630[0];
            anim=*(u8 **)(anim+0x14);
            duration=(f32)*(s32 *)(anim+0xb8);
            D_005AA628[0]=8;
            D_005AA61C[0]=0;
            D_005AA614[0]=duration;
            switch(mode) {
            case 0: break;
            case 1: FUN_0029ae60(0x9100,0x20000,0);FUN_0029aac0(0x9110,0x20000,-1);break;
            case 2: FUN_0029ae60(0x9100,0x20000,1);FUN_0029aac0(0x9110,0x20000,-1);break;
            }
            callback=FUN_00295300;
            task->callback=callback==0 ? 0 : callback;
        } else {
            callback=run_scene_hyper_control_controller;
            task->callback=callback==0 ? 0 : callback;
            run_scene_hyper_control_controller((u8 *)task);
        }
        break;
    }
}

