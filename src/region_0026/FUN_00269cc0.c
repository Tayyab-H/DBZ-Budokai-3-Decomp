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
typedef union { u128 aligned; MenuRecord *item[3]; } MenuRecordTriplet;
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
    u8 unknown58[0x38];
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
    sizeof(MenuRecord) == 0x60 && sizeof(MenuRecordTriplet) == 0x10 &&
    sizeof(MenuProfile) == 0xD680 && sizeof(MenuAction) == 0x28 &&
    offsetof(MenuScene, options) == 0x210 && offsetof(MenuScene, progress) == 0x240 &&
    offsetof(MenuScene, model_anim) == 0x1B0 && offsetof(MenuScene, selection) == 0x1E0 ? 1 : -1];

extern u8 *D_004707E0;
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

void FUN_00269cc0(void)
{
    MenuRecordTriplet option_items;
    MenuRecordTriplet context_items;
    MenuPositionSample anchored_sample;
    MenuVector negated_anchor;
    MenuArchive *archive;
    MenuGraph *selection;
    MenuRecord **opt_queue, **item_queue;
    s32 i;
    MenuRecord **write;
    MenuSource *node;
    MenuOptionPanel *options;
    MenuTrack *item, *model_anim, *meter;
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
        MenuSource **sources;
        MenuScene *scene;
        u8 *phase;
        sources = archive->sources;
        opt_queue = option_items.item;
        scene = MENU;
        i = 0;
        write = opt_queue;
        options = &scene->options;
        node = sources[0x10];
        phase = (u8 *)options;
        do {
            push_render_state_record(0);
            {
                const s32 command = *(const s32 *)(phase + offsetof(MenuOptionPanel, option_commands));
                if (command != 0)
                    DRAW_EFFECT(archive->timelines[command], *(const s32 *)(phase + offsetof(MenuOptionPanel, option_ticks)));
            }
            if (i == MENU->selected) {
                s32 selected = options->selected_effect;
                if (selected != 0) {
                    DRAW_EFFECT(archive->timelines[selected], options->tick);
                    goto option_record;
                }
            }
            DRAW_EFFECT(archive->timelines[options->command], options->tick);
        option_record:
            *write = acquire_render_record_buffer(node->timeline, 0.0f);
            append_render_queue_record(*write);
            if (i == MENU->selected)
                { MenuRecord *painted = *write; SET_WHITE(painted); }
            pop_render_state_record();
            node = node->sibling;
            ++i;
            phase += sizeof(s32);
            ++write;
        } while (i < 3);
    }

    {
        s32 item_index;
        MenuRecord **item_write;
        MenuTrack *item;
        MenuSource **sources;
        MenuScene *scene;
        sources = archive->sources;
        item_queue = context_items.item;
        scene = MENU;
        item_index = 0;
        item_write = item_queue;
        item = &scene->menu_item;
        node = sources[0x11];
    do {
        push_render_state_record(0);
        if (item_index == MENU->selected) {
            s32 alt = item->alternate;
            if (alt != 0) {
                DRAW_EFFECT(archive->timelines[alt], item->tick);
                goto menu_record;
            }
        }
        DRAW_EFFECT(archive->timelines[item->command], item->tick);
    menu_record:
        *item_write = acquire_render_record_buffer(node->timeline, 0.0f);
        append_render_queue_record(*item_write);
        if (item_index == MENU->selected) {
            { MenuRecord *painted = *item_write; SET_WHITE(painted); }
            selection->record->position.v.y = (*item_write)->position.v.y;
            selection->record->color.v.w *= (*item_write)->color.v.w;
            selection->child->record->position.v.y = (*item_write)->position.v.y;
            selection->child->record->color.v.w *= (*item_write)->color.v.w;
        }
        pop_render_state_record();
        node = node->sibling;
        ++item_index;
        ++item_write;
    } while (item_index < 3);
    }
    pop_render_state_record();

    build_and_dispatch_render_records_from_source_graph(archive->sources[MENU->controls.command], 1, MENU_TIME(MENU->controls.tick));
    collect_render_node_graph(selection, 1);
    i = 0;
    do {
        enqueue_render_graph_record(*opt_queue, 1);
        enqueue_render_graph_record(*item_queue, 1);
        ++i;
        ++opt_queue;
        ++item_queue;
    } while (i < 3);

    prepare_and_render_timeline_record(archive->timelines[MENU->lower_panel.command], MENU_TIME(MENU->lower_panel.tick));
    {
        MenuScene *scene = MENU;
        s32 logo = scene->logo.alternate;
        const void *short_tracks = scene->short_tracks;
        MenuTrack *logo_track = &scene->logo;
        if (logo >= 0)
            sample_short_time_track_value(short_tracks, logo, MENU_TIME(logo_track->tick));
    }
    model_anim = &MENU->model_anim;
    prepare_and_render_timeline_record(archive->timelines[model_anim->command], MENU_TIME(model_anim->tick));
    if (query_render_animation_mask(archive->timelines[model_anim->command], MENU_TIME(model_anim->tick)) == 0xFF) {
        sample_render_track_c_from_segment_chain(archive->timelines[0x60], &anchored_sample, 0, 0.0f);
        FUN_002c0470(MENU->model, &anchored_sample);
        FUN_002c0490(MENU->model, (s16)model_anim->alternate);
    } else {
        FUN_002c0490(MENU->model, -1);
    }

    {
        MenuRecord *anchor, *heading, *bar;
        s32 label;
        MenuTrack *meter;
        s32 middle, bar_id, suffix, profile;
        s32 percent;
        f32 amount;

        meter = &MENU->progress;
        if (meter->command != 0) {
            profile = MENU->profile;
            if (profile == 0) {
                middle = 0x4D; bar_id = 0x51; suffix = 0x4F; label = 0x54;
            } else {
                middle = 0x4D; bar_id = 0x58; suffix = 0x56; label = 0x5B;
            }
        } else {
            profile = MENU->profile;
            if (profile == 0) {
                middle = 0x4C; bar_id = 0x50; suffix = 0x4E; label = 0x52;
            } else {
                middle = 0x4C; bar_id = 0x57; suffix = 0x55; label = 0x59;
            }
        }

        {
            const MenuAction *action;
            s32 unlocked, available, count;
            const u8 *flag;

            flag = D_0058F680[profile].unlocked;
            action = D_004E0660;
            unlocked = 0;
            available = 0;
            count = 0;
            do {
                if ((s32)action->limit > 0) {
                    ++available;
                    if (*flag != 0)
                        ++unlocked;
                }
                ++count;
                ++action;
                ++flag;
            } while (count < 0x253);
            percent = (unlocked * 100) / available;
        }
        amount = (f32)percent / 100.0f;
        anchor = acquire_render_record_buffer(archive->timelines[0x54], 0.0f);
        negated_anchor.v.x = -anchor->position.v.x;
        negated_anchor.v.y = -anchor->position.v.y;
        negated_anchor.v.w = 1.0f;
        negated_anchor.v.z = 0.0f;
        enqueue_render_graph_record(anchor, 1);

        heading = acquire_render_record_buffer(archive->timelines[label], MENU_TIME(meter->tick));
        render_record_if_active(heading);
        prepare_and_render_timeline_record(archive->timelines[middle], MENU_TIME(meter->tick));
        bar = acquire_render_record_buffer(archive->timelines[bar_id], MENU_TIME(meter->tick));
        bar->x1 *= amount;
        bar->u1 *= amount;
        render_record_if_active(bar);
        enqueue_render_graph_record(bar, 1);
        prepare_and_render_timeline_record(archive->timelines[suffix], MENU_TIME(meter->tick));

        push_render_state_record(0);
        apply_render_position_vector(&negated_anchor);
        apply_render_position_vector(&heading->position);
        enqueue_render_graph_record(heading, 1);
        build_and_dispatch_render_records_from_source_graph(archive->sources[0xE], 1, (f32)percent);
        pop_render_state_record();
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
