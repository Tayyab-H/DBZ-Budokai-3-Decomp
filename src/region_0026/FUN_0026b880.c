#include "m2c_prelude.h"
#include <stddef.h>

typedef struct MenuTimeline MenuTimeline;
typedef struct MenuEffect MenuEffect;
typedef struct MenuSource MenuSource;
typedef struct MenuGraph MenuGraph;
typedef struct MenuSceneObject MenuSceneObject;
typedef union MenuVector { u128 aligned; struct { f32 x, y, z, w; } v; } MenuVector;
typedef struct MenuTimeline {
    u8 unknown00[0xC];
    MenuEffect *effect;
} MenuTimeline;
struct MenuSource {
    u32 flags;
    MenuSource *sibling;
    u8 unknown08[8];
    MenuTimeline *timeline;
};
typedef struct {
    u8 unknown00[0x14];
    MenuSource **sources;
    u8 unknown18[4];
    MenuTimeline **timelines;
} MenuArchive;
typedef struct MenuRecord {
    u8 header[0x20];
    MenuVector position;
    f32 x0, y0, x1, y1, u0, v0, u1, v1;
    MenuVector color;
} MenuRecord;
struct MenuGraph {
    u8 unknown00[0x2C];
    MenuGraph *child;
    MenuRecord *record;
};
typedef union { u128 aligned; MenuRecord *item[4]; } MenuRecordQuartet;
typedef union { u128 aligned[2]; MenuVector vector; } MenuPositionSample;
typedef struct {
    s32 command;
    u8 unknown04[4];
    s32 tick;
    u8 unknown0C[4];
    s32 alternate;
} MenuTrack;
typedef struct {
    s32 command;
    u8 unknown04[4];
    s32 tick;
    u8 unknown0C[4];
    s32 option_commands[3];
    s32 option_ticks[3];
    s32 selected_effect;
} MenuOptionPanel;
typedef struct {
    u8 unknown00[0x20];
    MenuSceneObject *model;
    MenuArchive *archive;
    const void *texture;
    void *short_tracks;
    u8 unknown30[0x10];
    MenuVector overlay;
    s32 profile;
    s32 selected;
    u8 unknown58[5];
    u8 flags_05D;
    u8 unknown5E[0x32];
    MenuTrack backdrop;
    u8 unknownA4[0x1C];
    MenuTrack controls;
    u8 unknownD4[0x1C];
    MenuTrack menu_item;
    u8 unknown104[0x1C];
    MenuTrack lower_panel;
    u8 unknown134[0x4C];
    MenuTrack logo;
    u8 unknown194[0x1C];
    MenuTrack model_anim;
    u8 unknown1C4[0x1C];
    MenuTrack selection;
    u8 unknown1F4[0x1C];
    MenuOptionPanel options;
    u8 unknown23C[4];
    MenuTrack progress;
} MenuScene;
typedef struct { u8 prefix[0xD41D]; u8 unlocked[0x253]; u8 suffix[0x10]; } MenuProfile;
typedef struct { u8 prefix[0xD]; u8 limit; u8 tail[0x1A]; } MenuAction;

typedef char MenuLayout[
    sizeof(MenuRecord) == 0x60 && sizeof(MenuRecordQuartet) == 0x10 &&
    sizeof(MenuProfile) == 0xD680 && sizeof(MenuAction) == 0x28 &&
    offsetof(MenuScene, options) == 0x210 && offsetof(MenuScene, progress) == 0x240 &&
    offsetof(MenuScene, model_anim) == 0x1B0 && offsetof(MenuScene, selection) == 0x1E0 ? 1 : -1];

extern u8 *D_004707E0;
extern const MenuVector *D_004707F0;
extern const MenuAction D_004E0660[];
extern MenuProfile D_0058F680[];
extern const void *D_00470704;
extern u32 D_0047070C;
extern s32 D_00470708, D_00470238;
extern f32 D_004703BC;

extern void set_resource_translation_context(const void *, u32);
extern void queue_zbuf_register_update(s32, s32);
extern void push_render_state_record(const void *);
extern void pop_render_state_record(void);
extern void load_default_render_state_record(void *);
extern void build_and_dispatch_render_records_from_source_graph(const MenuSource *, s32, f32);
extern MenuGraph *build_render_node_from_source(const MenuSource *, f32);
extern void collect_render_queue_records(MenuGraph *);
extern void collect_render_node_graph(MenuGraph *, s32);
extern MenuRecord *acquire_render_record_buffer(const MenuTimeline *, f32);
extern void append_render_queue_record(MenuRecord *);
extern void enqueue_render_graph_record(MenuRecord *, s32);
extern void render_record_if_active(MenuRecord *);
extern void apply_render_effect(MenuEffect *, const void *, const void *, const void *, f32);
extern void prepare_and_render_timeline_record(const MenuTimeline *, f32);
extern s8 sample_short_time_track_value(const void *, s32, f32);
extern s32 query_render_animation_mask(const MenuTimeline *, f32);
extern void sample_render_track_c_from_segment_chain(const MenuTimeline *, MenuPositionSample *, s32, f32);
extern void FUN_002c0470(MenuSceneObject *, const MenuPositionSample *);
extern void FUN_002c0490(MenuSceneObject *, s32);
extern void apply_render_position_vector(const void *);
extern void emit_tiled_quad_packet(s32, const void *, s32, s32, s32, f32);

#define MENU ((MenuScene *)D_004707E0)
#define MENU_TIME(tick) ((f32)(tick) * D_004703BC)
#define DRAW_EFFECT(timeline, ticks) apply_render_effect((timeline)->effect, 0, 0, 0, MENU_TIME(ticks))
#define SET_WHITE(record) do {              \
    f32 alpha = (record)->color.v.w;        \
    (record)->color.v.x = 1.0f;             \
    (record)->color.v.y = 1.0f;             \
    (record)->color.v.z = 1.0f;             \
    (record)->color.v.w = alpha;            \
} while (0)

static inline void set_menu_white(MenuVector *color,f32 one)
{
    f32 alpha=color->v.w; color->v.x=one;color->v.y=one;color->v.z=one;color->v.w=alpha;
}

static inline void copy_menu_vector(MenuVector *dest,const MenuVector *source)
{
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(source)
        sqc2 vf1, 0(dest)
    }
}

void FUN_0026b880(void)
{
    MenuRecordQuartet items;
    MenuPositionSample anchored_sample;
    MenuTrack *track;
    MenuArchive *archive;
    MenuGraph *selection;
    MenuSource *node;
    s32 i;
    const void *texture = MENU->texture;

    D_00470704 = texture;
    D_0047070C = 0x11401000;
    D_00470708 = 0;
    set_resource_translation_context(texture, 0x11401000);
    D_00470238 = 0;
    queue_zbuf_register_update(0, 1);
    archive = MENU->archive;

    push_render_state_record(0);
    load_default_render_state_record(0);
    build_and_dispatch_render_records_from_source_graph(archive->sources[MENU->backdrop.command], 1, MENU_TIME(MENU->backdrop.tick));
    push_render_state_record(0);
    selection = build_render_node_from_source(archive->sources[MENU->selection.command], MENU_TIME(MENU->selection.tick));
    collect_render_queue_records(selection);
    {
        MenuScene *scene;
        MenuSource **sources;
        sources = archive->sources;
        i = 0;
        scene = MENU;
        node = sources[0xF];
        track = &scene->menu_item;
    }
    goto test_items;
draw_item:
    push_render_state_record(0);
    if (i == MENU->profile) {
        s32 alternate = track->alternate;
        if (alternate != 0)
            DRAW_EFFECT(archive->timelines[alternate], track->tick);
    }
    DRAW_EFFECT(archive->timelines[track->command], track->tick);
    items.item[i] = acquire_render_record_buffer(node->timeline, 0.0f);
    append_render_queue_record(items.item[i]);
    if (i == MENU->profile) {
        set_menu_white(&items.item[i]->color,1.0f);
        {
            MenuRecord *item=items.item[i];
            MenuRecord *record=selection->record;
            f32 z=record->position.v.z;
            copy_menu_vector(&record->position,&item->position);
            selection->record->color.v.w *= items.item[i]->color.v.w;
            selection->record->position.v.z = z;
            copy_menu_vector(&selection->child->record->position,&items.item[i]->position);
            selection->child->record->color.v.w *= items.item[i]->color.v.w;
            selection->child->record->position.v.z = z;
        }
    }
    pop_render_state_record();
    node = node->sibling;
    ++i;
test_items:
    if (i < 4)
        goto draw_item;

    pop_render_state_record();
    build_and_dispatch_render_records_from_source_graph(archive->sources[MENU->controls.command], 1, MENU_TIME(MENU->controls.tick));
    i = 0;
    goto test_queue;
queue_item:
    enqueue_render_graph_record(items.item[i], 1);
    ++i;
test_queue:
    if (i < 4)
        goto queue_item;
    collect_render_node_graph(selection, 1);
    push_render_state_record(0);
    {
        MenuScene *scene = MENU;
        const MenuVector *offset = D_004707F0;
        track = &scene->lower_panel;
        if (offset && !(scene->flags_05D & 1))
            apply_render_position_vector(offset);
        prepare_and_render_timeline_record(archive->timelines[track->command], (f32)track->tick);
    }
    {
        MenuScene *scene = MENU;
        s32 logo = scene->logo.alternate;
        const void *short_tracks = scene->short_tracks;
        track = &scene->logo;
        if (logo >= 0)
            sample_short_time_track_value(short_tracks, logo, MENU_TIME(track->tick));
    }
    pop_render_state_record();
    track = &MENU->model_anim;
    prepare_and_render_timeline_record(archive->timelines[track->command], (f32)track->tick);
    if (query_render_animation_mask(archive->timelines[track->command], MENU_TIME(track->tick)) == 0xFF) {
        sample_render_track_c_from_segment_chain(archive->timelines[0x60], &anchored_sample, 0, 0.0f);
        FUN_002c0470(MENU->model, &anchored_sample);
        FUN_002c0490(MENU->model, (s16)track->alternate);
    } else {
        FUN_002c0490(MENU->model, -1);
    }
    pop_render_state_record();
    {
        f32 alpha, zero;
        zero = 0.0f;
        alpha = MENU->overlay.v.w;
        if (alpha != zero)
            emit_tiled_quad_packet(0x902, &MENU->overlay, -1, 0x44, 0, zero);
    }
    queue_zbuf_register_update(0, 0);
}
