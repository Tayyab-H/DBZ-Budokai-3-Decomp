#include "m2c_prelude.h"
typedef struct tcb_record Task;
typedef void (*Callback)(Task *);
extern s32 FUN_00143d60(s32,s32,s32,s32 *);
extern s32 FUN_00143f20(s32,s32,f32);
extern s32 FUN_0021c3d0(s32);
extern s32 FUN_0021c620(u32);
extern void FUN_0021d260(f32 *,f32 *);
extern void *acquire_render_record_buffer(const void *,f32);
extern void enqueue_render_graph_record(void *,s32);
extern void *memset_001258f8(void *,s32,u32);
extern Task *register_tcb(Callback,Callback,u32,u32,u32,const char *);
extern void retire_tcb_record(Task *);
extern void sample_render_track_d_from_segment_chain(f32,void *,void *,s32);
extern void set_resource_translation_context(const void *,u32);
extern const char D_0046A5E0[],D_0046A5F0[];
typedef struct {u32 field0,field4; f32 width,height;} TilePanelMetrics; extern TilePanelMetrics D_0044F720;
extern u8 *D_0046FDFC;
extern Callback *D_0046FE00[2];
extern Callback *D_0046FE08[2];
extern TilePanelMetrics *D_0046FE10[2];
extern u32 D_00470238,D_00470708,D_0047070C;
extern const void *D_00470704;
extern f32 D_004E0614[];
extern void *D_0058BAE0[];
extern u8 D_0058BAF0[],D_0058BB10[];
extern s32 D_0058BB38[];
extern void FUN_002214b0(Task *);
extern void FUN_00223da0(Task *);
#define I(p,o) (*(s32 *)((p)+(o)))
#define H(p,o) (*(s16 *)((p)+(o)))
#define P(p,o) (*(u8 **)((p)+(o)))
#define T(p,o) (*(Task **)((p)+(o)))
void FUN_00225020(s32 key,s32 mode,s32 bank) {
    u8 *state=D_0046FDFC;
    u8 *current,*payload; TilePanelMetrics *data;
    s32 status;
    Callback update;
    Task *parent,*child;
    Task **old_child;
    Callback render;
    const void *resource;
    if(I(state,0xe30)&1) status=-1;
    else status=H(state,0xe44);
    if(status!=-1) {
    I(state,0xe30)|=1;
    memset_001258f8(D_0058BAE0,0,0x70);
    D_0058BB38[0]=1;
    resource=P(state,0xed8);
    D_00470704=resource;
    D_0047070C=0x04040000;
    D_00470708=0;
    set_resource_translation_context(resource,0x04040000);
    D_00470238=0;
    D_0058BAE0[0]=acquire_render_record_buffer(P(P(P(state,0xedc),0x1c),0),0.0f);
    sample_render_track_d_from_segment_chain(0.0f,P(P(P(state,0xedc),0x1c),0),D_0058BAF0,-1);
    sample_render_track_d_from_segment_chain(0.0f,P(P(P(state,0xedc),0x1c),0x38),D_0058BB10,-1);
    if(T(state,0xef0)) retire_tcb_record(T(state,0xef0));
    if(key==-1 && bank==0) {
        render=FUN_00223da0;
        update=FUN_002214b0;
    } else {
        s32 index=H(state,0xdf0);
        render=D_0046FE00[bank][index];
        update=D_0046FE08[bank][index];
    }
    parent=0;
    if(render) {
        parent=register_tcb(render,0,0x5420,0x1000,0x02000000,D_0046A5E0);
        T(state,0xef0)=parent;
    } else {
        current=D_0046FDFC;
        I(current,0xe30)&=~1;
        enqueue_render_graph_record(D_0058BAE0[0],1);
        D_0058BAE0[0]=0;
        if(T(current,0xef0)) {
            old_child=(Task **)((u8 *)T(current,0xef0)+0x30);
            if(*old_child) retire_tcb_record(*old_child);
            retire_tcb_record(T(current,0xef0));
            *old_child=0;
            T(current,0xef0)=0;
        }
    }
    payload=0;
    if(parent) {
        payload=(u8 *)parent+0x30;
        memset_001258f8(payload,0,0x38);
        if(key!=-1) I(payload,0x18)=I((u8 *)FUN_0021c620(FUN_0021c3d0(key)),0x18);
    }
    if(payload && update) {
        child=register_tcb(update,0,0x3a90,0x1000,0x02000000,D_0046A5F0);
        T(payload,0)=child;
        P((u8 *)child,0x30)=payload;
    }
    H(state,0xe44)=-1;
    H(state,0xe42)=key;
    H(state,0xe40)=mode;
    H(state,0xe46)=bank;
    data=(H(state,0xe42)==-1 && !H(state,0xe46)) ? &D_0044F720 : &D_0046FE10[H(state,0xe46)][H(state,0xdf0)];
    FUN_0021d260(&data->width,&data->height);
    FUN_00143f20(0,0,D_004E0614[0]);
    if(!(D_004E0614[0]<=0.0f)) FUN_00143d60(0,0,0x15,0);
    }
}
