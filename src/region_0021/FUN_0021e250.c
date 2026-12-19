#include "m2c_prelude.h"
void build_render_record_from_timeline(s32, void *, f32);
void pop_render_state_record(void);
void prepare_and_render_timeline_record(s32, f32);
void push_render_state_record(s32);
void render_record_if_active(void *);
void set_resource_translation_context(s32, s32);
typedef struct { u8 pad[0xED8]; s32 resource; void *timeline; } Context;
extern Context *D_0046FDFC;
extern s32 D_00470238, D_00470704, D_00470708, D_0047070C;
typedef struct { u8 pad[0x60]; } Record;
#define FIELD(p,t,o) (*(t *)((u8 *)(p)+(o)))
#define TIMELINE(p,o) FIELD(FIELD((p)->timeline,void *,0x1C),s32,o)
typedef struct { u8 pad0[0xA]; s16 offset; u8 padC[4]; s16 flags; u8 pad12[2]; s32 index; s32 count; u8 pad1C[8]; f32 frame; } Input;
void FUN_0021e250(Input *arg0)
{
    Record record;
    f32 frame;
    Context *context;
    s32 count;
    s32 index;
    s32 resource;
    index = arg0->index + arg0->offset;
    count = arg0->count;
    context = D_0046FDFC;
    if (index >= count) index -= count;
    if (count > 0) count--;
    resource = context->resource;
    D_00470704 = resource;
    D_0047070C = 0x04040000;
    D_00470708 = 0;
    set_resource_translation_context(resource,0x04040000);
    D_00470238 = 0;
    push_render_state_record(0);
    prepare_and_render_timeline_record(TIMELINE(context,0x74),0.0f);
    pop_render_state_record();
    push_render_state_record(0);
    if (arg0->flags&1) {
        prepare_and_render_timeline_record(TIMELINE(context,0x7C),arg0->frame);
    } else {
        prepare_and_render_timeline_record(TIMELINE(context,0x78),0.0f);
    }
    pop_render_state_record();
    push_render_state_record(0);
    if (arg0->flags&2) {
        prepare_and_render_timeline_record(TIMELINE(context,0x84),arg0->frame);
    } else {
        prepare_and_render_timeline_record(TIMELINE(context,0x80),0.0f);
    }
    pop_render_state_record();
    if (count == 0) frame = 0.0f;
    else frame = (30.0f * (f32)index)/(f32)count;
    push_render_state_record(0);
    build_render_record_from_timeline(TIMELINE(context,0x70),&record,frame);
    pop_render_state_record();
    render_record_if_active(&record);
}
