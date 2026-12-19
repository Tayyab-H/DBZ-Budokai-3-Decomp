#include "m2c_prelude.h"
typedef struct { s32 frames; u8 opaque[12]; } Track;
typedef struct { u8 opaque[0x18]; Track *tracks; } TrackGroup;
typedef struct { u8 opaque[0x2c]; TrackGroup *groups[16]; } Model;
typedef struct {
    u8 pad0[0x540];
    Model *model;
    u8 pad1[0xfc];
    s32 selected;
    f32 elapsed;
    s32 advance_while_paused;
    u8 pad2[0x20];
    volatile s8 disabled;
} Animation;
typedef struct { u8 opaque[0x88ec]; s32 paused; f32 elapsed_step; } Scene;
extern Scene *D_00470570;

void advance_character_animation_track_request(void *context)
{
    Animation *a = context;
    Scene *scene = D_00470570;
    Model *model;
    s32 selection;
    f32 next;
    s32 last;
    s32 group;
    u32 index;
    TrackGroup *resource;
    if (a->disabled) return;
    model = a->model;
    if (!model) return;
    selection = a->selected;
    if (selection < 0) return;
    if (scene->paused && !a->advance_while_paused) return;
    index = (u32)selection & 0xffffu;
    group = (selection >> 16) - 1;
    resource = model->groups[group];
    last = (s32)((u32)resource->tracks[index].frames - 1u);
    next = scene->elapsed_step;
    a->elapsed += next;
    next = a->elapsed;

    if (next < (f32)last) goto done;
    if (!a->disabled) {
        a->selected = -1;
        a->elapsed = 0.0f;
        a->advance_while_paused = 0;
    }
done: return;
}
