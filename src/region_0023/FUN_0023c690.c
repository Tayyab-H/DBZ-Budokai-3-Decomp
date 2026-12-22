#include "m2c_prelude.h"
#include <stddef.h>
typedef struct Timeline Timeline;
typedef struct RenderSource RenderSource;
typedef union RenderRecord {
    u128 aligned;
    struct {
        u32 kind, flags;
        u8 reserved08[0x30];
        f32 width;
        u8 reserved3C[4];
        f32 left;
        u8 reserved44[4];
        f32 right;
        u8 reserved4C[0x14];
    } f;
} RenderRecord;
typedef struct RenderNode {
    u8 reserved00[0x28];
    struct RenderNode *sibling, *child;
    RenderRecord *record;
} RenderNode;
typedef struct {
    u8 reserved00[0x14];
    RenderSource **sources;
    u8 reserved18[4];
    Timeline **timelines;
} RendererArchive;
typedef struct {
    u8 reserved00[0xE84];
    u8 *texture;
    RendererArchive *archive;
} RendererResources;
typedef struct {
    u32 flags;
    u8 reserved04[0x1C];
    s32 step;
    u8 reserved24[0x10];
    f32 animation_time, overlay_time;
} RendererActor;
typedef struct {
    u8 reserved00[0xE8];
    s32 interpolating;
    f32 passed, length;
} RendererTransition;
typedef struct {
    u8 reserved00[0x10];
    RenderRecord *cached;
    f32 segment_progress[7];
    s32 compact[7];
} RendererSlots;
typedef union {
    u128 aligned[2];
    struct { f32 x0, x1, amount, shift; s32 compact; } f;
} BarWindow;
typedef union {
    u128 aligned;
    struct { f32 r,g,b,a; } f;
} BarColor;

typedef char Layout[
    sizeof(RenderRecord)==0x60 && offsetof(RenderNode,record)==0x30 &&
    offsetof(RendererSlots,compact)==0x30 && offsetof(RendererTransition,passed)==0xEC && sizeof(BarWindow)==0x20 ? 1 : -1];

extern RendererResources *D_0046FDFC;
extern u8 *D_00470704;
extern u32 D_00470708, D_0047070C, D_00470238;
extern u8 D_0058BF70[];
extern s32 FUN_0021c3d0(s32), FUN_0021c400(s32), FUN_0021c430(s32);
extern void FUN_0021bea0(RenderNode *, s32);
extern void FUN_0023bbe0(s32, const BarWindow *, BarColor *, f32);
extern RenderNode *build_render_node_from_source(const RenderSource *,f32);
extern void build_render_record_from_timeline(const Timeline *,RenderRecord *,f32);
extern void collect_and_render_records_for_node(RenderNode *);
extern void collect_render_node_graph(RenderNode *,s32);
extern void pop_render_state_record(void);
extern void push_render_state_record(s32);
extern void render_record_if_active(RenderRecord *);
extern void set_render_dispatch_mode(s32);
extern void set_resource_translation_context(u8 *,s32);

#define TRANSLATE() do {                        \
    u8 *texture=resources->texture;              \
    D_00470704=texture;                          \
    D_0047070C=0x04010000;                       \
    D_00470708=0;                               \
    set_resource_translation_context(texture,0x04010000); \
} while (0)
#define PRESENT(node) do {                     \
    FUN_0021bea0((node),0x18);                   \
    collect_and_render_records_for_node(node); \
    collect_render_node_graph((node),1);        \
} while (0)
#define BAR(mode,time) FUN_0023bbe0((mode),&window,&tint,(time))
#define TINT(red,green,blue,alpha) do {         \
    tint.f.r = (red); *green_field = (green);   \
    *blue_field = (blue); *alpha_field = (alpha); \
} while (0)

void FUN_0023c690(s32 side, s32 remaining, s32 auxiliary)
{
    RenderRecord record;
    BarColor tint;
    BarWindow window;
    RendererResources *resources = D_0046FDFC;
    RendererSlots *slots = (RendererSlots *)(D_0058BF70 + (u32)side * 0x64u + 0x210u);
    s32 id = FUN_0021c3d0(side);
    RendererActor *actor = (RendererActor *)(u32)FUN_0021c400(id);
    const RendererTransition *transition = (const RendererTransition *)(u32)FUN_0021c430(id);
    (void)auxiliary;
    if (transition->interpolating) {
        f32 multiplier = transition->passed / transition->length;
        TRANSLATE();
        D_00470238 = 0;
        if (actor->flags & 0x100000u) {
            RenderNode *root;
            RenderNode *child;
            s32 right_side;
            push_render_state_record(0);
            right_side = side & 1;
            root = build_render_node_from_source(resources->archive->sources[right_side + 0x2C],actor->animation_time);
            pop_render_state_record();
            child = root->child;
            if (child != 0) {
                do {
                    RenderRecord *rec = child->record;
                    f32 width = rec->f.right - rec->f.left;
                    if (right_side != 0) {
                        f32 scaled = width * multiplier;
                        rec->f.width *= multiplier;
                        child->record->f.left = child->record->f.right - scaled;
                    } else {
                        f32 scaled = width * multiplier;
                        rec->f.width *= multiplier;
                        child->record->f.right = child->record->f.left + scaled;
                    }
                    child = child->sibling;
                } while (child != 0);
            }
            PRESENT(root);
        } else {
            RenderNode *root;
            multiplier *= 100.0f;
            push_render_state_record(0);
            root = build_render_node_from_source(resources->archive->sources[(side & 1) + 0x2A],multiplier);
            pop_render_state_record();
            PRESENT(root);
        }
    } else if (actor->flags & 0x400u) {
        slots->cached->f.flags |= 0x18u;
        render_record_if_active(slots->cached);
    } else {
        s32 i;
        s32 right_side;
        f32 *x1, *amount, *green_field, *blue_field, *alpha_field;
        u8 *segment = (u8 *)slots;
        TRANSLATE();
        D_00470238 = 0;
        set_resource_translation_context(resources->texture,0x04010000);
        i = 0;
        x1 = &window.f.x1;
        amount = &window.f.amount;
        green_field = &tint.f.g;
        blue_field = &tint.f.b;
        alpha_field = &tint.f.a;
        right_side = side & 1;
        do {
            f32 maximum;
            if (right_side) {
                f32 end = 549.0f - 11.0f * (f32)i;
                *x1 = end;
                window.f.x0 = end - 9.0f;
                maximum = 1000.0f;
                *amount = maximum;
                window.f.shift = *(s32 *)(segment + offsetof(RendererSlots, compact)) ? -4.0f : -6.0f;
                window.f.compact = *(s32 *)(segment + offsetof(RendererSlots, compact));
            } else {
                f32 start = 50.0f + 11.0f * (f32)i;
                window.f.x0 = start;
                *x1 = 9.0f + window.f.x0;
                maximum = 1000.0f;
                *amount = maximum;
                window.f.shift = *(s32 *)(segment + offsetof(RendererSlots, compact)) ? 4.0f : 6.0f;
                window.f.compact = *(s32 *)(segment + offsetof(RendererSlots, compact));
            }
            set_render_dispatch_mode(1);
            TINT(1.0f,1.0f,1.0f,0.8f);
            BAR(0,0.0f);
            *amount = *(f32 *)(segment + offsetof(RendererSlots, segment_progress));
            if (actor->flags & 0x100000u) {
                s32 tick, group;
                TINT(1.0f,0.0f,0.0f,1.0f);
                tick = actor->step;
                group = tick / 1000;
                if (group == i)
                    *amount = (f32)(tick % 1000);
                else if (i < group)
                    *amount = maximum;
                else
                    *amount = 0.0f;
                BAR(2,0.0f);
                if (actor->animation_time < 15.0f) {
                    f32 fade;
                    tint.f.r = 1.0f;
                    fade = actor->animation_time / 15.0f;
                    fade = (0.5f < fade) ? 0.5f : fade;
                    *green_field = 1.0f - fade;
                    fade = actor->animation_time / 15.0f;
                    fade = (1.0f < fade) ? 1.0f : fade;
                    *blue_field = 1.0f - fade;
                    *alpha_field = 1.0f;
                    BAR(4,0.0f);
                } else {
                    TINT(1.0f,1.0f,1.0f,1.0f);
                    *amount = *(f32 *)(segment + offsetof(RendererSlots, segment_progress));
                    BAR(3,actor->animation_time + 10.0f * (f32)i);
                }
            } else {
                f32 progress = *(f32 *)(segment + offsetof(RendererSlots, segment_progress));
                if (!(progress <= maximum)) {
                    f32 fade;
                    tint.f.r = 1.0f;
                    *green_field = 1.0f;
                    fade = (progress - maximum) / 10.0f;
                    fade = (1.0f < fade) ? 1.0f : fade;
                    *blue_field = 1.0f - fade;
                    *alpha_field = 1.0f;
                    BAR(4,0.0f);
                } else {
                    if (maximum == progress) {
                        TINT(1.0f,1.0f,0.0f,1.0f);
                    } else if (i == 0) {
                        TINT(1.0f,0.0f,0.0f,1.0f);
                    } else {
                        TINT(1.0f,0.6f,0.0f,1.0f);
                    }
                    BAR(1,0.0f);
                }
            }
            set_render_dispatch_mode(0);
            ++i;
            segment += sizeof(s32);
        } while (i < 7);
        if (remaining < 1000 && !(actor->flags & 0x100000u)) {
            TRANSLATE();
            D_00470238 = 0;
            push_render_state_record(0);
            build_render_record_from_timeline(resources->archive->timelines[right_side + 0x28], &record, actor->overlay_time);
            pop_render_state_record();
            record.f.flags |= 0x18u;
            render_record_if_active(&record);
        }
    }
    if ((actor->flags & 0x100000u) && actor->animation_time <= 15.0f) {
        RenderNode *root;
        TRANSLATE();
        D_00470238 = 0;
        push_render_state_record(0);
        root = build_render_node_from_source(resources->archive->sources[(side & 1) + 0x27],actor->animation_time);
        pop_render_state_record();
        PRESENT(root);
    }
}

