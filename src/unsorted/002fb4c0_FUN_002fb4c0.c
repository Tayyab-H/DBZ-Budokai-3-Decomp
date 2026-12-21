#include "m2c_prelude.h"

typedef struct { const void *records[0x48]; } ResultsRenderTable;
typedef struct { u8 prefix[0x1C]; ResultsRenderTable *table; } ResultsResources;
typedef struct { s32 mode; u32 aux; const void *phase; } ResultsMenuData;
typedef struct { u8 prefix[0x30]; ResultsMenuData data; } ResultsMenu;
typedef struct { s32 flags[2]; s32 frame; } ResultsClock;
typedef struct {
    u8 prefix[0x28];
    const void *resource;
    const void *alternate_resource;
    u8 gap30[4];
    ResultsResources *resources;
    u8 gap38[8];
    ResultsMenu *menu;
    u8 gap44[8];
    s32 mode;
    u8 gap50[8];
    s32 displayed_score;
    u8 gap5c[0x18];
    void *alternate_task;
    u8 gap78[0x1E4];
    ResultsClock clock;
} ResultsState;
typedef struct { u8 prefix[0x24]; f32 time; } RenderRecord;
typedef struct ViewTransformRecord {
    f32 source_vector[4];
    f32 vector_operand_10[4];
    f32 orientation[4];
    f32 orientation_angle;
    f32 vertical_fov_radians;
    u32 flags;
    u32 unknown_3C;
} ViewTransformRecord;
typedef struct ProjectionScaleOutput {
    u8 unknown_00_to_3B[0x3C];
    f32 vertical_scale;
} ProjectionScaleOutput;
typedef union {
    f32 parameters[24];
    ProjectionScaleOutput scale;
} CameraProjectionParameters;

extern ResultsState *D_00470974;
extern const void *D_00470704;
extern f32 D_004703BC;
extern u32 D_0047070C, D_00470708, D_00470238;
extern s8 D_005CA030[];
extern const u8 D_003F0800[];
extern void initialize_vu_matrix_state_stack(void);
extern void initialize_identity_matrix(void *);
extern void FUN_00300d20(s32);
extern void set_resource_translation_context(const void *, u32);
extern void queue_zbuf_register_update(s32, s32);
extern void prepare_and_render_timeline_record(const void *, f32);
extern RenderRecord *acquire_render_record_buffer(const void *, f32);
extern void render_record_if_active(RenderRecord *);
extern void enqueue_render_graph_record(RenderRecord *, s32);
extern void FUN_002fab70(void);
extern void FUN_002faff0(void *);
extern s32 FUN_002840d0(void);
extern s32 FUN_00284100(void);
extern void FUN_00284130(void);
extern void initialize_view_transform_parameters(u32 *);
extern void fill_default_view_projection_parameters(f32 *);
extern void configure_view_projection_state(void *, f32, f32);
extern void save_vu_matrix_and_load_optional(const void *);
extern void compute_projection_scale_and_apply_view(ProjectionScaleOutput *, ViewTransformRecord *, f32);
extern void FUN_00209e50(s32);
extern void transform_four_vectors_with_two_global_matrices(const void *);
extern s32 push_vu_register_state(const void *);
extern s32 pop_vu_register_states(u32);
extern void dispatch_descriptor_record_phase_callbacks(const void *);

#define RESULT_DRAW(offset) \
    prepare_and_render_timeline_record(resources->table->records[(offset) / 4], (f32)clock->frame * D_004703BC)

void FUN_002fb4c0(s32 arg0)
{
    ViewTransformRecord view;
    CameraProjectionParameters projection;
    ResultsMenuData *menu;
    ResultsClock *clock;
    ResultsResources *resources;
    s32 overlay;
    const void *resource;

    initialize_vu_matrix_state_stack();
    initialize_identity_matrix(0);
    menu = &D_00470974->menu->data;
    FUN_00300d20(arg0);
    if (D_005CA030[0] == 1)
    {
        overlay = 1;
    }
    else
    {
        overlay = 0;
    }
    resource = D_00470974->resource;
    resources = D_00470974->resources;
    D_0047070C = 0x11406000;
    D_00470704 = resource;
    D_00470708 = 0;
    set_resource_translation_context(resource, 0x11406000);
    D_00470238 = 0;
    queue_zbuf_register_update(0, 1);
    clock = &D_00470974->clock;

    switch (D_00470974->mode) {
    case 1:
        RESULT_DRAW(0x88);
        if (overlay) {
            RESULT_DRAW(0xB0);
            RESULT_DRAW(0xB4);
            FUN_002fab70();
            RESULT_DRAW(0xA8);
            RESULT_DRAW(0xAC);
        } else {
            RESULT_DRAW(0xB0);
            RESULT_DRAW(0xB4);
            queue_zbuf_register_update(0, 0);
            FUN_002faff0(D_00470974->alternate_task);
            queue_zbuf_register_update(0, 1);
            D_00470704 = resource;
            D_0047070C = 0x11406000;
            D_00470708 = 0;
            set_resource_translation_context(resource, 0x11406000);
            D_00470238 = 0;
            RESULT_DRAW(0xA8);
            RESULT_DRAW(0xAC);
        }
        RESULT_DRAW(0x94);
        RESULT_DRAW(0x98);
        RESULT_DRAW(0x9C);
        break;
    case 2:
        RESULT_DRAW(0x6C);
        RESULT_DRAW(0x68);
        if (overlay) {
            FUN_002fab70();
        } else {
            queue_zbuf_register_update(0, 0);
            FUN_002faff0(D_00470974->alternate_task);
            queue_zbuf_register_update(0, 1);
            D_00470704 = resource;
            D_0047070C = 0x11406000;
            D_00470708 = 0;
            set_resource_translation_context(resource, 0x11406000);
            D_00470238 = 0;
        }
        RESULT_DRAW(0x78);
        RESULT_DRAW(0x7C);
        break;
    }

    if (D_00470974->mode == 2) {
        const void *alternate;
        initialize_view_transform_parameters((u32 *)&view);
        fill_default_view_projection_parameters(projection.parameters);
        configure_view_projection_state(projection.parameters, 0.0f, 0.0f);
        save_vu_matrix_and_load_optional(0);
        compute_projection_scale_and_apply_view(&projection.scale, &view, 480.0f);
        FUN_00209e50(0);
        transform_four_vectors_with_two_global_matrices(0);
        /* VU0 macro code */
        asm volatile {
            vmove.xyzw vf28, vf24
            vmove.xyzw vf29, vf25
            vmove.xyzw vf30, vf26
            vmove.xyzw vf31, vf27
        }
        alternate = D_00470974->alternate_resource;
        D_0047070C = 0x11407000;
        D_00470704 = alternate;
        D_00470708 = 0;
        set_resource_translation_context(alternate, 0x11407000);
        D_00470238 = 0;
        push_vu_register_state(D_003F0800);
        dispatch_descriptor_record_phase_callbacks(menu->phase);
        pop_vu_register_states(1);
    }

    if (overlay) {
        RenderRecord *main_record, *digit;
        s32 score;
        s32 count;
        D_00470704 = resource;
        D_0047070C = 0x11406000;
        D_00470708 = 0;
        set_resource_translation_context(resource, 0x11406000);
        D_00470238 = 0;
        main_record = acquire_render_record_buffer(resources->table->records[0x34 / 4],
                                                  (f32)clock->frame * D_004703BC);
        render_record_if_active(main_record);
        if (FUN_002840d0() && menu->mode > (3 - 1)) {
            score = 0;
        } else {
            s32 base_score = FUN_00284100();
            score = (s32)((u32)D_00470974->displayed_score - (u32)base_score);
        }
        count = 0;
        do {
            digit = acquire_render_record_buffer(resources->table->records[0x40 / 4 + count],
                                                 (f32)(score % 10));
            digit->time = main_record->time;
            render_record_if_active(digit);
            enqueue_render_graph_record(digit, 1);
            score /= 10;
            ++count;
        } while (score != 0);
        if (count > 3) {
            digit = acquire_render_record_buffer(resources->table->records[0x58 / 4], 0.0f);
            digit->time = main_record->time;
            render_record_if_active(digit);
            enqueue_render_graph_record(digit, 1);
        }
        enqueue_render_graph_record(main_record, 1);
        RESULT_DRAW(0x5C);
        FUN_00284130();
    }
    queue_zbuf_register_update(0, 0);
}
