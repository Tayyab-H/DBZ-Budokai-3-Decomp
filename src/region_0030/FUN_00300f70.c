#include "m2c_prelude.h"
#include <stddef.h>

typedef union {
    u128 aligned;
    struct { f32 x,y,z,w; } f;
    f32 lane[4];
} ResultsVector;
typedef struct Timeline Timeline;
typedef struct ResultsRecord {
    u8 header[0x18];
    s16 glyph;
} ResultsRecord;
typedef struct {
    u8 header[0x1C];
    Timeline **timelines;
} ResultsArchive;
typedef struct {
    u8 header[0x30];
    f32 x,y;
} ResultsPanel;
typedef struct {
    s32 animation;
    u8 unknown04[4];
    s32 tick;
    u8 unknown0C[8];
} ResultsTrack;
typedef struct {
    u8 unknown00[6];
    u8 enabled;
    u8 unknown07;
    s16 glyph;
    u8 unknown0A[0xA];
} ResultsOption;
typedef struct {
    u8 header[0xC];
    s32 layout;
} ResultsModelData;
typedef struct {
    ResultsModelData *info;
} ResultsModel;
typedef struct {
    f32 x,y,z,scale;
    s32 quality, yaw, orientation;
} ResultsPose;
typedef struct {
    u8 prefix[0x24];
    u8 *texture;
    u8 bytes28[8];
    ResultsArchive *archive;
    u8 bytes34[0x10];
    ResultsPanel *panel;
    u8 bytes48[0x2C];
    ResultsModel *models[2];
    ResultsTrack first;
    u8 bytes90[0x4C];
    ResultsTrack second;
    u8 bytesF0[0x7C];
    ResultsTrack selected;
    u8 bytes180[0x16C];
    ResultsOption options[32];
} ResultsScene;
typedef union {
    ResultsVector alignment[4];
    struct {
        f32 source_vector[4], operand[4], orientation[4];
        f32 angle, vertical_fov_radians;
        u32 flags, unknown3C;
    } f;
} ResultsView;
typedef struct {
    u8 prefix[0x3C];
    f32 vertical_scale;
} ProjectionScale;
typedef union {
    ResultsVector alignment[6];
    f32 parameters[24];
    ProjectionScale scale;
} ResultsProjection;

typedef char ResultLayout[
    sizeof(ResultsView)==0x40 && sizeof(ResultsProjection)==0x60 &&
    sizeof(ResultsTrack)==0x14 && sizeof(ResultsOption)==0x14 &&
    sizeof(ResultsScene)==0x56C && offsetof(ResultsScene,options)==0x2EC && offsetof(ResultsScene,selected)==0x16C &&
    sizeof(ResultsPose)==0x1C ? 1 : -1];

extern ResultsScene *D_00470974;
extern const ResultsVector D_00458A90;
extern const ResultsPose D_004580B0[][2];
extern f32 D_004701B0[2];
extern f32 D_004701A8, D_0046FD80, D_004703BC;
extern const void *D_00470704;
extern u32 D_00470708, D_0047070C, D_00470238;
extern s8 D_005D0080[];
extern s8 D_005D0082[];

extern void set_resource_translation_context(const void *,u32);
extern void queue_zbuf_register_update(s32,s32);
extern void push_render_state_record(const void *);
extern void pop_render_state_record(void);
extern void load_default_render_state_record(void *);
extern void apply_render_position_vector(const ResultsVector *);
extern void prepare_and_render_timeline_record(const Timeline *,f32);
extern ResultsRecord *acquire_render_record_buffer(const Timeline *,f32);
extern void render_record_if_active(ResultsRecord *);
extern void enqueue_render_graph_record(ResultsRecord *,s32);
extern void FUN_002ff610(void), FUN_002feed0(s32), FUN_002fdf70(s32), FUN_002fe1b0(s32), FUN_002fe7a0(ResultsOption *), FUN_002fe5a0(void);
extern void initialize_vu_matrix_state_stack(void);
extern void initialize_identity_matrix(void *);
extern void initialize_view_transform_parameters(void *);
extern void fill_default_view_projection_parameters(f32 *);
extern void configure_view_projection_state(void *,f32,f32);
extern void compute_projection_scale_and_apply_view(ProjectionScale *,ResultsView *,f32);
extern void transform_four_vectors_with_two_global_matrices(const void *);
extern void initialize_shared_render_vector_state(void);
extern void update_derived_render_direction(const f32 *);
extern void mask_and_set_render_feature_flags(s32,u32);
extern s32 push_vu_register_state(const void *), pop_vu_register_states(u32);
extern void compose_vu_translation_from_three_axes(f32,f32,f32);
extern void scale_active_vu_matrix_xyz_from_scalars(f32,f32,f32);
extern void FUN_0013b500(s32), rotate_loaded_vu_matrix_pair_about_y(s32), FUN_0013b750(s32);
extern void FUN_0029db00(ResultsModel *,f32);
extern void FUN_00133b50(s32,s32);
extern u8 *D_004706CC;
static void FUN_002f9710(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3)
{
    f32 width, height;
    s32 *table;
    table = (s32 *)*(s32 *)(arg1 + 0x14);
    table = (s32 *)((u8 *)table + (s32)arg1);
    arg1 += table[arg2 - *(s32 *)(arg1 + 0x18)];
    width = (f32)*(s16 *)(arg1 + 0x10);
    height = (f32)*(s16 *)(arg1 + 0x12);
    if (arg3 & 1) {
        *(f32 *)(arg0 + 0x34) = 0.0f;
        *(f32 *)(arg0 + 0x3C) = height * *(f32 *)(D_004706CC + 0x3C);
    } else if (arg3 & 2) {
        *(f32 *)(arg0 + 0x34) = -height * *(f32 *)(D_004706CC + 0x3C);
        *(f32 *)(arg0 + 0x3C) = 0.0f;
    } else {
        *(f32 *)(arg0 + 0x34) = (-height / 2.0f) * *(f32 *)(D_004706CC + 0x3C);
        *(f32 *)(arg0 + 0x3C) = (height / 2.0f) * *(f32 *)(D_004706CC + 0x3C);
    }
    if (arg3 & 8) {
        *(f32 *)(arg0 + 0x30) = 0.0f;
        *(f32 *)(arg0 + 0x38) = width * *(f32 *)(D_004706CC + 0x38);
    } else if (arg3 & 0x10) {
        *(f32 *)(arg0 + 0x30) = -width * *(f32 *)(D_004706CC + 0x38);
        *(f32 *)(arg0 + 0x38) = 0.0f;
    } else {
        *(f32 *)(arg0 + 0x30) = (-width / 2.0f) * *(f32 *)(D_004706CC + 0x38);
        *(f32 *)(arg0 + 0x38) = (width / 2.0f) * *(f32 *)(D_004706CC + 0x38);
    }
    *(s32 *)(arg0 + 0x40) = 0;
    *(s32 *)(arg0 + 0x44) = 0;
    *(f32 *)(arg0 + 0x48) = width;
    *(f32 *)(arg0 + 0x4C) = height;
}


#define TIME(tick) ((f32)(tick) * D_004703BC)
#define DRAW(offset) prepare_and_render_timeline_record(archive->timelines[(offset)/4],TIME(clock->tick))
#define SET_TEXTURE() do {                     \
    D_00470704 = texture;                       \
    D_0047070C = 0x11405000;                    \
    D_00470708 = 0;                             \
    set_resource_translation_context(texture,0x11405000); \
} while (0)

void FUN_00300f70(void)
{
    ResultsVector offset;
    ResultsView view;
    ResultsProjection projection;
    ResultsVector direction;
    ResultsScene *scene;
    ResultsArchive *archive;
    u8 *texture;
    const f32 *panel_y;
    ResultsTrack *clock;
    s32 i;
    ResultsRecord *label_record, *source;
    s32 model_side, glyph_side;
    ResultsVector *vector = &offset;

    scene = D_00470974;
    archive = scene->archive;
    texture = scene->texture;
    panel_y = &scene->panel->y;
    offset.f.x = scene->panel->x;
    offset.f.y = *panel_y;
    offset.f.z = 0.0f;
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1,0(vector)
        vsub.xyz vf1,vf0,vf1
        sqc2 vf1,0(vector)
    }
    SET_TEXTURE();
    D_00470238 = 0;
    queue_zbuf_register_update(0,1);
    push_render_state_record(0);
    load_default_render_state_record(0);
    apply_render_position_vector(&D_00458A90);
    prepare_and_render_timeline_record(archive->timelines[D_00470974->first.animation],TIME(D_00470974->first.tick));
    FUN_002ff610();
    prepare_and_render_timeline_record(archive->timelines[D_00470974->second.animation],TIME(D_00470974->second.tick));
    FUN_002feed0(*D_005D0082);
    FUN_002fdf70(1);
    FUN_002fe1b0(1);
    push_render_state_record(0);
    load_default_render_state_record(0);
    apply_render_position_vector(&offset);

    i = 0;
    goto options_test;
draw_option:
    {
        ResultsOption *option = (ResultsOption *)((u8 *)D_00470974 + offsetof(ResultsScene,options) + (u32)i * sizeof(ResultsOption));
        if (option->enabled != 0)
            FUN_002fe7a0(option);
    }
    ++i;
options_test:
    if (i < (s32)(1u << (u32)*D_005D0082))
        goto draw_option;
    pop_render_state_record();
    FUN_002fe5a0();
    pop_render_state_record();
    push_render_state_record(0);
    load_default_render_state_record(0);
    apply_render_position_vector(&D_00458A90);
    prepare_and_render_timeline_record(archive->timelines[0x298/4],0.0f);
    clock = &D_00470974->selected;
    DRAW(0x24C);
    DRAW(0x258);
    DRAW(0x264);
    DRAW(0x270);
    DRAW(0x274);
    DRAW(0x278);
    DRAW(0x27C);

    queue_zbuf_register_update(0,0);
    initialize_vu_matrix_state_stack();
    initialize_identity_matrix(0);
    initialize_view_transform_parameters(&view);
    fill_default_view_projection_parameters(projection.parameters);
    configure_view_projection_state(&projection,0.0f,0.0f);
    compute_projection_scale_and_apply_view(&projection.scale,&view,480.0f);
    transform_four_vectors_with_two_global_matrices(0);
    initialize_shared_render_vector_state();
    direction.f.z = 1.0f;
    direction.f.w = 1.0f;
    direction.f.x = 0.0f;
    direction.f.y = 0.0f;
    update_derived_render_direction(direction.lane);
    D_0046FD80 = 0.08f;
    mask_and_set_render_feature_flags(-1,4);

    model_side = 0;
    goto models_test;
draw_model:
    {
        const ResultsPose *pose = &D_004580B0[D_00470974->models[(u32)model_side]->info->layout][(u32)model_side];
        push_vu_register_state(0);
        compose_vu_translation_from_three_axes(pose->x * D_004701B0[(u32)model_side],pose->y + D_004701A8,pose->z);
        scale_active_vu_matrix_xyz_from_scalars(pose->scale,pose->scale,pose->scale);
        FUN_0013b500(pose->quality);
        rotate_loaded_vu_matrix_pair_about_y(pose->yaw);
        FUN_0013b750(pose->orientation);
        FUN_0029db00(D_00470974->models[(u32)model_side],1.0f);
        pop_vu_register_states(1);
    }
    ++model_side;
models_test:
    if (model_side < 2)
        goto draw_model;
    initialize_shared_render_vector_state();
    FUN_00133b50(0,0);
    SET_TEXTURE();
    D_00470238 = 0;
    queue_zbuf_register_update(0,1);
    DRAW(0x280);
    DRAW(0x28C);

    glyph_side = 0;
    goto glyphs_test;
draw_glyph:
    {
        s32 label;
        s32 placement;
        s32 entry;

        if (glyph_side != 0) label = 0x69;
        else label = 0x67;
        label_record = acquire_render_record_buffer(archive->timelines[label],TIME(clock->tick));
        entry = D_005D0080[(u32)glyph_side];
        {
            u32 row_offset;
            u32 row_address;
            ResultsOption *option;
            row_offset = (u32)entry * sizeof(ResultsOption);
            row_address = row_offset + (u32)D_00470974;
            option = (ResultsOption *)(row_address + offsetof(ResultsScene,options));
            source = acquire_render_record_buffer(archive->timelines[0x6D + option->glyph],0.0f);
        }
        label_record->glyph = source->glyph;
        if (glyph_side != 0) placement = 0x14;
        else placement = 0xC;
        FUN_002f9710((u8 *)label_record,texture,label_record->glyph,placement);
        render_record_if_active(label_record);
        enqueue_render_graph_record(source,1);
        enqueue_render_graph_record(label_record,1);
    }
    ++glyph_side;
glyphs_test:
    if (glyph_side < 2)
        goto draw_glyph;
    pop_render_state_record();
    queue_zbuf_register_update(0,0);
}
