#include "m2c_prelude.h"
typedef struct MenuTask {u8 pad[0x1C]; void (*callback)();} MenuTask;
typedef struct MenuState {u8 pad0[0x14]; s32 mode; u8 pad18[0x60]; s32 translation; s32 transition; s32 node; u8 pad84[0x14]; f32 elapsed;} MenuState;
typedef union MenuQuad {u128 align;f32 v[4];} MenuQuad;
typedef struct MenuSnapshot { MenuQuad position; s32 attribute; } MenuSnapshot;
extern void FUN_00133b50(s32,s32);
extern s32 FUN_00143d60(s32,s32,s32,s32 *);
extern void FUN_00143f20(s32,s32,f32);
extern void FUN_001f0530(void);
extern void FUN_001f0660(void);
extern void FUN_002a6fd0(void);
extern void FUN_002e3f60(s32,s32,s32);
extern void advance_render_animation_node(s32,f32);
extern void collect_render_queue_records(s32);
extern void flush_render_queue_records(void);
extern void pop_render_state_record(void);
extern void push_render_state_record(s32);
extern void set_render_runtime_word_00470714(s16);
extern void set_resource_translation_context(s32,s32);
extern s32 D_00470238,D_00470704,D_00470708,D_0047070C;
extern MenuState *D_004708D0;
extern u16 D_00492FCE[];
extern s8 D_004B4B63[];
extern u8 D_004E05DC[];
extern f32 D_004E0614[];
extern u8 D_004E6560[];
extern MenuSnapshot D_005AB3A0;
extern void FUN_002a76e0(void);
extern void FUN_002a7820(MenuTask *);
static inline void install_menu_callback(MenuTask *task, void (*callback)())
{
    task->callback=(callback==0)?0:callback;
}
void FUN_002a7940(MenuTask *task)
{
    MenuState *state=D_004708D0;
    s32 translation;
    s32 node;
    FUN_00133b50(0,0);
    {u8 *config=D_004E05DC; s16 *option=(s16 *)(config+0x1C); set_render_runtime_word_00470714(*option);}
    translation=state->translation;
    D_00470704=translation;
    D_0047070C=0x890000;
    D_00470708=0;
    set_resource_translation_context(translation,0x890000);
    D_00470238=0;
    node=state->node;
    push_render_state_record(0);
    push_render_state_record(0);
    advance_render_animation_node(node,1.0f);
    pop_render_state_record();
    collect_render_queue_records(node);
    pop_render_state_record();
    FUN_002a6fd0();
    flush_render_queue_records();
    if(D_00492FCE[D_004B4B63[0]*0x5C]&0x4000) {
        FUN_00143f20(0,0,D_004E0614[0]);
        if(!(D_004E0614[0]<=0.0f)) FUN_00143d60(0,0,3,0);
        state->elapsed=0.0f;
        if(state->transition==0) {
            u8 *row;
            s32 attribute;
            MenuSnapshot *snapshot;
            FUN_001f0530();
            {u8 *base=D_004E6560;
             snapshot=&D_005AB3A0;
             row=base+*(s8 *)(base+0x2AEF0)*0x1210+0x80;
             attribute=*(s32 *)(row+0x11D0);}
            {
                MenuQuad *src=(MenuQuad *)(row+0x11C0);
                MenuQuad *dst=&snapshot->position;
                /* VU0 macro code */
                asm volatile {lqc2 vf1,0(src)
                              sqc2 vf1,0(dst)}
            }
            snapshot->attribute=attribute;
            FUN_002e3f60(2,-1,0);
            install_menu_callback(task,FUN_002a7820);
            return;
        }
        if(state->mode==0x40000002) FUN_001f0660();
        install_menu_callback(task,FUN_002a76e0);
    }
}
