#include "m2c_prelude.h"

typedef struct RenderStateRecord RenderStateRecord;
typedef struct RenderRecordNode RenderRecordNode;
typedef struct RenderNodeView {
    u8 pad00[0x30];
    u8 *position_record;
} RenderNodeView;

typedef void (*SceneCallback)(void);
typedef struct SceneState {
    u8 pad00[0xC];
    u8 *resource;
    u8 pad10[0x2B8];
    RenderRecordNode *node;
    u8 pad2cc[0xE4];
    u8 vector_3b0[16];
    u8 vector_3c0[16];
    u8 pad3d0[0x40];
    s32 mode;
} SceneState;
extern SceneState *D_00470934;
extern u8 *D_00470704;
extern s32 D_00470708, D_0047070C, D_00470238;

extern void push_render_state_record(const RenderStateRecord *);
extern void pop_render_state_record(void);
extern void apply_render_position_vector(const f32 *);
extern void set_resource_translation_context(u8 *, s32);
extern void advance_render_animation_node(RenderRecordNode *, f32);
extern void collect_render_queue_records(u8 *);

static inline void restore_position(RenderRecordNode *node, const u8 *restore)
{
    if (restore != 0) {
        const u8 *source = restore;
        u8 *destination = ((RenderNodeView *)node)->position_record + 0x50;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(destination)
        }
    }
}

static inline void render_node(SceneState *state, RenderRecordNode *node, const f32 *position, const u8 *restore)
{
    u8 *resource;
    push_render_state_record(0);
    push_render_state_record(0);
    if (position != 0)
        apply_render_position_vector(position);
    resource = state->resource;
    D_00470704 = resource;
    D_00470708 = 0;
    D_0047070C = 0;
    set_resource_translation_context(resource, 0);
    D_00470238 = 0;
    advance_render_animation_node(node, 1.0f);
    pop_render_state_record();
    restore_position(node, restore);
    collect_render_queue_records((u8 *)node);
    pop_render_state_record();
}


typedef struct { f32 x,y,z,w; } Vec;
extern void FUN_002d4530(Vec *, Vec *);
extern void FUN_002d4a70(const u8 *, const u8 *);

typedef struct SceneDisplaySettings { u8 pad00[0x1C]; s16 index; u8 pad1e[6]; s32 x,y; } SceneDisplaySettings;
extern SceneDisplaySettings D_004E05DC;
void FUN_002d4bc0(void) {
 Vec c,b,a;
 SceneDisplaySettings *display=&D_004E05DC;
 SceneState *scene, *ctx;
 RenderRecordNode *node;
 scene=D_00470934;
 { u8 *dst=(u8 *)&c; const u8 *src=scene->vector_3b0;
 /* VU0 macro code */
 asm volatile {
 lqc2 vf1, 0(src)
 sqc2 vf1, 0(dst)
 }
 }
 { u8 *dst=(u8 *)&b; const u8 *src=scene->vector_3c0;
 /* VU0 macro code */
 asm volatile {
 lqc2 vf1, 0(src)
 sqc2 vf1, 0(dst)
 }
 }
 FUN_002d4530(&a,&c);
 ctx=D_00470934;
 b.w=c.w;
 node=scene->node;
 render_node(ctx,node,&a.x,(const u8 *)&c);
 if (display->index==0) FUN_002d4a70((const u8 *)&c,(const u8 *)&b);
 else FUN_002d4a70((const u8 *)&b,(const u8 *)&c);
}