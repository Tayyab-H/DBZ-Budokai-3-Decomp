#include "m2c_prelude.h"

typedef union { s128 q; f32 f[4]; } TimelineVector;
typedef union { s128 q[2]; u32 word[8]; } TimelineMask;
typedef union { s128 q[2]; s32 word[8]; } TimelineMap;
typedef union { s128 q[2]; f32 word[8]; } TimelineLimit;
typedef struct { u8 pad[0x20]; TimelineVector position; } TimelineRecord;
typedef struct { u8 pad[0x30]; TimelineRecord *record; } TimelineNode;
typedef struct { TimelineVector position; u8 sample[32]; TimelineNode *nodes[8]; TimelineRecord *records[6]; } TimelineContext;
typedef struct { u8 pad[0x4c]; u16 flags; u8 pad4e[2]; s16 ticks[8]; f32 frame[8]; } TimelineInput;
typedef struct { u8 pad[0x1c]; void **tracks; } TimelineArchive;
typedef struct { u8 pad[0xe64]; const void *resource; u8 pad_e68[4]; TimelineArchive *archive; } TimelineOwner;
extern TimelineOwner *D_0046FDFC;
extern TimelineMask D_00450100;
extern TimelineMap D_00450120;
extern TimelineLimit D_00450140;
extern const void *D_00470704;
extern u32 D_00470708, D_0047070C, D_00470238;
extern void set_resource_translation_context(const void *, u32);
extern void push_render_state_record(s32);
extern void pop_render_state_record(void);
extern void set_render_record_value(void *,s32,f32);
extern void update_render_animation_node(void *);
extern void sample_render_track_d_from_segment_chain(f32,void *,void *,s32);
extern void FUN_0021c080(void *,void *,s32);
extern void build_render_record_from_timeline(void *,void *,f32);

void FUN_0023ab60(s32 flags, u8 *context_bytes, u8 *input_bytes, s32 unused)
{
    TimelineContext *context=(TimelineContext *)context_bytes;
    TimelineInput *input=(TimelineInput *)input_bytes;
    TimelineMask mask;
    TimelineMap map;
    TimelineLimit limit;
    TimelineArchive *archive;
    s16 *ticks;
    const void *resource;
    TimelineNode *node;
    s32 selected;
    s32 i;
    resource = D_0046FDFC->resource;
    archive = D_0046FDFC->archive;
    ticks = input->ticks;
    mask = D_00450100;
    map = D_00450120;
    limit = D_00450140;
    D_00470704 = resource;
    D_0047070C = 0x04001000;
    D_00470708 = 0;
    set_resource_translation_context(resource,0x04001000);
    D_00470238 = 0;
    push_render_state_record(0);
    for (i=0; i<8; ++i) {
        node = context->nodes[i];
        if (node != 0) {
            f32 time = (f32)ticks[i];

            if (!(time < limit.word[i])) time = limit.word[i];
            set_render_record_value(node,1,time);
            update_render_animation_node(node);
            if ((input->flags & mask.word[i]) && map.word[i] != -1) {
                if ((i == 4 && (input->flags & 0x20)) || (i == 5 && (input->flags & 0x80))) {
                    TimelineVector *dest;
                    TimelineVector *base = &context->position;
                    if (flags & 1) selected = 19; else selected = 17;
                    sample_render_track_d_from_segment_chain(input->frame[i],archive->tracks[50],context->sample,-1);
                    FUN_0021c080(node,context->sample,3);
                    { TimelineRecord *out = context->records[map.word[i]]; build_render_record_from_timeline(archive->tracks[selected],out,input->frame[i]); }
                    context->records[map.word[i]]->position.f[1] = node->record->position.f[1];
                    dest = &context->records[map.word[i]]->position;
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf1,0(dest)
                        lqc2 vf2,0(base)
                        vadd.xyz vf1,vf1,vf2
                        sqc2 vf1,0(dest)
                    }
                } else {
                    TimelineVector *dest;
                    TimelineVector *base = &context->position;
                    if (flags & 1) selected = 18; else selected = 16;
                    sample_render_track_d_from_segment_chain(input->frame[i],archive->tracks[49],context->sample,-1);
                    FUN_0021c080(node,context->sample,3);
                    { TimelineRecord *out = context->records[map.word[i]]; build_render_record_from_timeline(archive->tracks[selected],out,input->frame[i]); }
                    context->records[map.word[i]]->position.f[1] = node->record->position.f[1];
                    {
                        TimelineRecord *out=context->records[map.word[i]];
                        const TimelineVector *source;
                        dest=&out->position;
                        source=&out->position;
                        /* VU0 macro code */
                        asm volatile {
                            lqc2 vf1,0(source)
                            lqc2 vf2,0(base)
                            vadd.xyz vf1,vf1,vf2
                            sqc2 vf1,0(dest)
                        }
                    }
                }
            }
        }
    }
    pop_render_state_record();
}


