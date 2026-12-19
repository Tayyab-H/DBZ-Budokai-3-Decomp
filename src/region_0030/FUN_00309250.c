#include "m2c_prelude.h"
#include "chooser_tcb.h"

/* Mode 1 owns a 0x20-byte scene and two registered chooser tasks.
 * Their initialized 0x14-byte work areas are inline at TCB+0x30. */
typedef struct AnimationContext { u8 pad[0x10]; void *secondary; } AnimationContext;
typedef struct { AnimationContext *context; u32 flags; s32 mask; u32 modes; f32 frame; } RenderRecordNode;

typedef struct {
    u8 before;
    u8 side_ready[2];
    u8 after;
} SceneFlags;
typedef struct {
    u8 *source, *header;
    tcb_record *chooser[2];
    SceneFlags flags;
    RenderRecordNode *node;
    f32 remaining, opacity;
} Scene;
typedef struct { u8 unused[6]; u8 flags; } Dialog;
typedef struct { u8 head[0xE]; u16 press; u8 rest[0xB8-0x10]; } Pad;
typedef struct { s32 id; u8 head[0x8C]; s64 bits; u8 rest[0xD680-0x98]; } ActionEntry;

extern u8 D_00492FC0[];
extern s32 D_00470838[2];
extern u8 D_0058F680[];
extern s64 D_004B4B48[];
extern f32 D_004E0614[];
extern u8 *D_00470704;
extern u32 D_0047070C, D_00470708, D_00470238;
extern void set_resource_translation_context(u8 *, s32);
extern void advance_render_animation_node(RenderRecordNode *, f32);
extern void collect_render_queue_records(u8 *);
extern void FUN_0027d330(void *, s64);
extern s32 FUN_00143f20(s32, s32, f32), FUN_00143d60(s32, s32, s32, s32 *);
extern s8 FUN_0027daa0(void *), FUN_0027dab0(void *);
extern void FUN_0027dac0(void *, s8), FUN_0027db20(void *), FUN_0030d170(void *, s16);
extern void FUN_001f0830(s32,s32), FUN_001f0810(s32,s32), FUN_002e6b50(void);
extern void FUN_00309050(tcb_record *), FUN_003090f0(tcb_record *);
#define NEXT(task, fn) ((task)->frame_callback = (fn) == 0 ? 0 : (fn))

void FUN_00309250(tcb_record *task)
{
    ChooserWork *work;
    u8 leave;
    s32 side;
    u8 *row;
    Pad *pad;
    Scene *scene = (Scene *)task->rest[1];
    leave=0;
    {
    RenderRecordNode *nodes[1] = {0};
    u8 *header;
    s32 i,j,final_side;
    nodes[0]=scene->node;
    header=scene->header;
    D_00470704=header; D_0047070C=0x2000; D_00470708=0;
    set_resource_translation_context(header,0x2000); D_00470238=0;
    for(i=0;i<1;++i) {
        RenderRecordNode *n = nodes[i];
        if (n) { advance_render_animation_node(n,1.0f); collect_render_queue_records((u8 *)n); }
    }
    for(side=0,row=(u8 *)scene,pad=(Pad *)D_00492FC0;side<2;++side,row+=sizeof(tcb_record *),++pad) {
        tcb_record *sub = *(tcb_record **)(row + 8);
        work = (ChooserWork *)((u8 *)sub + 0x30);
        for(j=0;j<2;++j)
            if((D_00470838[j]&0x7FFF)==4) D_004B4B48[0]|=((ActionEntry *)D_0058F680)[j].bits;
        FUN_0027d330(work->dialog,D_004B4B48[0]);
        if(pad->press&0x1000) {
            FUN_00143f20(0,0,D_004E0614[0]);
            if (!(D_004E0614[0]<=0.0f)) FUN_00143d60(0,0,5,0);
            if (work->dialog) {
                switch (FUN_0027dab0(work->dialog)) {
                case 4: leave=1; break;
                case 5:
                    if(FUN_0027daa0(work->dialog)==1) {
                        Dialog *dialog = (Dialog *)((tcb_record *)work->dialog)->rest[1];
                        dialog->flags&=(u8)~8;
                        FUN_0027dac0(work->dialog,4);
                    }
                    break;
                }
            }
            if (work->transition) {
                switch (FUN_0030d140(work->transition)) {
                case 1: FUN_0030d170(work->transition,4); break;
                case -1: leave=1; break;
                }
            }
        }
    }
    if (leave) {
        for(final_side=0,row=(u8 *)scene;final_side<2;++final_side,row+=sizeof(tcb_record *)) {
            ChooserWork *work = (ChooserWork *)((u8 *)*(tcb_record **)(row + 8) + 0x30);
            if (work->dialog) FUN_0027db20(work->dialog);
            if (work->transition) FUN_0030d300(work->transition);
        }
        FUN_001f0830(0x17,1); FUN_001f0810(10,0);
        NEXT(task,FUN_00309050);
    } else {
        for(i=0;i<2;++i) if (!scene->flags.side_ready[i]) return;
        FUN_002e6b50(); NEXT(task,FUN_003090f0);
    }
}
}
