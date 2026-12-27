#include "m2c_prelude.h"
typedef union {u128 q;f32 f[4];} Vector;
typedef struct {Vector row[8];} PositionTable;
typedef struct RenderStateRecord RenderStateRecord;
typedef struct RenderRecordNode RenderRecordNode;
typedef struct {u8 pad[0x30];u8 *position_record;} RenderNodeView;
typedef struct {u8 pad0[0xc];u8 *resource;u8 pad10[0x100];RenderRecordNode *nodes[8][10];u8 pad250[0x118];void (*callback)(void);u8 pad36c[0x14];s32 selection;u8 pad384[0x1c];f32 time;} SceneState;
extern s8 D_004B4B40[];
extern const s8 D_00456B10[10];
extern const PositionTable D_00456C00;
extern SceneState *D_00470934;
extern u8 *D_00470704;
extern s32 D_00470708,D_0047070C,D_00470238;
extern s8 D_004703F4;
extern void FUN_002d7050(void);
extern void push_render_state_record(const RenderStateRecord *);
extern void pop_render_state_record(void);
extern void apply_render_position_vector(const f32 *);
extern void set_resource_translation_context(u8 *,s32);
extern void advance_render_animation_node(RenderRecordNode *,f32);
extern void collect_render_queue_records(u8 *);
static inline void restore_color(RenderRecordNode *node,const u8 *color) {
    if(color) {
        const u8 *source=color;
        u8 *destination=((RenderNodeView *)node)->position_record+0x50;
        /* VU0 macro code */
        asm volatile {lqc2 vf1,0(source)
                      sqc2 vf1,0(destination)}
    }
}
static inline void render_node(SceneState *state,RenderRecordNode *node,const u8 *position,const f32 *color) {
    u8 *resource;
    push_render_state_record(0);
    push_render_state_record(0);
    if(position) apply_render_position_vector((const f32 *)position);
    resource=state->resource;
    D_00470704=resource;
    D_00470708=0;
    D_0047070C=0;
    set_resource_translation_context(resource,0);
    D_00470238=0;
    advance_render_animation_node(node,1.0f);
    pop_render_state_record();
    restore_color(node,(const u8 *)color);
    collect_render_queue_records((u8 *)node);
    pop_render_state_record();
}
static inline s32 find_selection_code(s8 code) {
    s32 j=0;
    goto test_code;
next_code:
    if(D_00456B10[j]!=code) goto advance;
    return j;
advance:
    ++j;
test_code:
    if(j<10) goto next_code;
    return 0;
}
void FUN_002d6890(void) {
    f32 color[4],position[4];
    PositionTable positions;
    SceneState *scene=D_00470934;
    const s8 *selection=D_004B4B40+scene->selection*10+0x2ba86;
    f32 step;
    s32 i;
    if(D_004703F4!=3) step=1.0f;else step=1.2f;
    scene->time+=step;
    if(!(scene->time<50.0f)) {
        scene->callback=FUN_002d7050;
        color[0]=1.0f;color[1]=1.0f;color[2]=1.0f;color[3]=1.0f;
        if(!(scene->time<60.0f)) color[3]=1.0f;
        else color[3]=(scene->time-50.0f)/10.0f;
        for(i=0;i<8;i++) {
            s8 code;
            s32 j;
            RenderRecordNode *node;
            SceneState *ctx;
            positions=D_00456C00;
            {
                const Vector *source=&positions.row[i];
                f32 *out=position;
                /* VU0 macro code */
                asm volatile {lqc2 vf1,0(source)
                              sqc2 vf1,0(out)}
            }
            code=selection[i+2];
            j=find_selection_code(code);
            ctx=D_00470934;
            node=scene->nodes[i][j];
            render_node(ctx,node,(const u8 *)position,color);
        }
    }
}

