#include "m2c_prelude.h"
typedef union {u128 aligned;f32 lane[4];} ResultsVector;
typedef struct Timeline Timeline;
typedef struct {u8 header[0x14];void **graphs;u8 pad18[4];Timeline **timelines;} ResultsArchive;
typedef struct {u8 header[0x30];f32 x,y;} ResultsPanel;
typedef struct {s32 animation;u8 pad04[4];s32 tick;u8 pad0C[8];} ResultsTrack;
typedef struct {s32 animation;u8 pad04[4];s32 tick;u8 pad0C[0x24];} GraphTrack;
typedef struct {
    s32 frame;
    s8 mode;
    u8 unknown5;
    u8 enabled;
    u8 unknown7;
    s16 primary;
    s16 secondary;
    f32 x;
    f32 y;
} TimelineRow;
typedef struct { f32 x, y, z, w; } RenderVec4;
typedef struct { u128 b, c; } PushPair;
typedef struct { RenderVec4 a; PushPair pair; RenderVec4 d, e; } RenderStateRecord;
typedef struct { u128 a, b; } DefaultPair;
typedef struct { RenderVec4 d, e; } DefaultTail;
typedef struct { RenderVec4 a; DefaultPair pair; DefaultTail tail; } DefaultRenderRecord;
typedef struct {
    u8 prefix[0x24];u8 *texture;u8 bytes28[8];ResultsArchive *archive;u8 bytes34[0x10];ResultsPanel *panel;u8 pad48[0x34];ResultsTrack first;u8 pad90[0x4C];ResultsTrack second;u8 padF0[0xAC];GraphTrack graphs[4];u8 pad25C[0x90];TimelineRow options[32];
} ResultsScene;
extern ResultsScene *D_00470974;
extern const ResultsVector D_00458A90;
extern f32 D_004703BC;
extern const void *D_00470704;
extern u32 D_00470708,D_0047070C,D_00470238;
extern s8 D_005D0082[];
extern void set_resource_translation_context(u8 *,s32);
extern void queue_zbuf_register_update(u32,u32);
extern void push_render_state_record(const RenderStateRecord *);
extern void load_default_render_state_record(DefaultRenderRecord *);
extern void pop_render_state_record(void);
extern void apply_render_position_vector(const f32 *);
extern void prepare_and_render_timeline_record(void *,f32);
extern void FUN_002ff610(void),FUN_002feed0(s32),FUN_002fdf70(s32),FUN_002fe1b0(s32),FUN_002fe7a0(TimelineRow *);
void FUN_00301530(void) {
    ResultsVector offset;
    ResultsScene *scene; ResultsArchive *archive; u8 *texture; const f32 *panel_y;
    ResultsTrack *clock; s32 i; ResultsVector *vector=&offset;
    scene=D_00470974; archive=scene->archive; texture=scene->texture;
    panel_y=&scene->panel->y; offset.lane[0]=scene->panel->x; offset.lane[1]=*panel_y;
    offset.lane[2]=0.0f;
    /* Retail leaves the fourth lane as it was on the stack. */
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1,0(vector)
        vsub.xyz vf1,vf0,vf1
        sqc2 vf1,0(vector)
    }
    D_00470704=texture;
    D_0047070C=0x11405000;
    D_00470708=0;
    set_resource_translation_context(texture,0x11405000);
    D_00470238=0;
    queue_zbuf_register_update(0,1);
    push_render_state_record(0);
    load_default_render_state_record(0);
    apply_render_position_vector(D_00458A90.lane);
    clock=&D_00470974->first;
    prepare_and_render_timeline_record(archive->timelines[clock->animation],(f32)clock->tick*D_004703BC);
    ++clock->tick;
    FUN_002ff610();
    clock=&D_00470974->second;
    prepare_and_render_timeline_record(archive->timelines[clock->animation],(f32)clock->tick*D_004703BC);
    ++clock->tick;
    FUN_002feed0(*D_005D0082);
    FUN_002fdf70(0);
    FUN_002fe1b0(0);
    pop_render_state_record();
    push_render_state_record(0);
    apply_render_position_vector(offset.lane);
    i=0;
    goto options_test;
draw_option:
    {TimelineRow *option=(TimelineRow *)((u8 *)D_00470974+0x2EC+(u32)i*sizeof(TimelineRow));if(option->enabled)FUN_002fe7a0(option);}
    ++i;
options_test:
    if(i<(s32)(1u<<(u32)*D_005D0082))goto draw_option;
    pop_render_state_record();
    queue_zbuf_register_update(0,0);
}
