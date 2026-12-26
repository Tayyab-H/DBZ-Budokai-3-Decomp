#include "m2c_prelude.h"
#include "scene_transition_state.h"
#include "scene_runtime_quad_draw.h"
#include "scene_transition_overlay.h"
extern SceneTransitionOverlayState *D_00470938;
extern f32 D_0047042C,D_00470430,D_004E0614[];
extern const u16 D_00492FCE[],D_00493086[];
extern void FUN_002d2ad0(f32,f32 *,f32 *);
extern s32 FUN_00143f20(s32,s32,f32);
extern s32 FUN_00143d60(s32,s32,s32,s32 *);
extern void reconfigure_scene_video_display_mode(s32);
extern void finish_scene_transition_overlay_phase(void *);
#define PLAY_CUE(cue) do { FUN_00143f20(0,0,D_004E0614[0]); if(!(D_004E0614[0]<=0.0f)) FUN_00143d60(0,0,(cue),0); } while(0)
void update_scene_transition_overlay_from_input(void *task_context)
{
    SceneTransitionTaskCallbackSlot *task=task_context;
    f32 transition[4],resource[4],marker[4],shift[4],extent[4];
    s32 buttons;
    SceneTransitionOverlayState *state=D_00470938,*current;
    f32 one=1.0f;
    transition[0]=0.0f;
    buttons=D_00492FCE[0]|D_00493086[0];
    transition[1]=40.0f;
    transition[2]=one;
    transition[3]=one;
    resource[0]=540.0f;
    resource[1]=256.0f;

    resource[2]=one;
    resource[3]=one;
    FUN_002d2ad0(state->transition_progress,transition,resource);
    marker[0]=D_0047042C/2.0f;
    marker[1]=D_00470430/2.0f-40.0f;
    marker[2]=80.0f;
    current=D_00470938;
    marker[3]=1.0f;
    emit_scene_runtime_resource_quad(current->resource_header,3,0x80000,marker);
    shift[1]=256.0f;
    shift[0]=0.0f;
    shift[2]=one;
    extent[0]=80.0f;
    extent[1]=44.0f;
    current=D_00470938;
    shift[3]=one;
    extent[2]=one;
    extent[3]=one;
    render_scene_transition_overlay(current->resource_header,current->vertical_selection,shift,extent);
    if(buttons&0x1000) {
        SceneTransitionTaskCallback callback;
        PLAY_CUE(5);
        state->vertical_selection=1;
        callback=finish_scene_transition_overlay_phase;
        task->callback=callback==0 ? 0 : callback;
    } else if(buttons&0x4000) {
        SceneTransitionTaskCallback callback;
        PLAY_CUE(3);
        if(state->vertical_selection==0) reconfigure_scene_video_display_mode(2);
        callback=finish_scene_transition_overlay_phase;
        task->callback=callback==0 ? 0 : callback;
    } else if(buttons&0x50) {
        PLAY_CUE(2);
        state->vertical_selection++;
        state->vertical_selection &= 1;
    }
}

