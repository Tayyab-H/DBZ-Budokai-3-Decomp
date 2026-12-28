#include "m2c_prelude.h"
#include <stddef.h>

typedef struct {
    u8 prefix[4];
    s32 phase;
    s16 page;
    s16 selected_row;
    u8 gap0c[8];
    s32 first_row, row_count;
    f32 time;
    u8 gap20[0x10];
    f32 source_x, source_y;
} DispatchDisplay;
typedef struct {
    u8 prefix[0x10];
    s16 width, height;
} DispatchImage;
typedef struct {
    u8 prefix[0x14];
    s32 offset_table;
    s32 first_glyph;
} DispatchTexture;
typedef struct {
    u8 prefix[0x14];
    void **graphs;
    u8 pad18[4];
    void **timelines;
} DispatchResources;
typedef struct {
    u8 prefix[0xE30];
    u32 flags;
    u8 padE34[0xC];
    s16 fallback_character;
    s16 selected_character;
    u8 padE44[0x7C];
    const void *asset_slots[6];
    const DispatchTexture *texture;
    DispatchResources *resources;
} DispatchRuntime;
typedef union { u128 alignment; f32 values[4]; } DispatchColor;
typedef union {
    u128 alignment;
    struct {
        u8 prefix[0x18];
        s16 glyph;
        u8 pad1a[6];
        f32 x, y;
        u8 pad28[8];
        f32 left, top, right, bottom;
        f32 u0, v0, u1, v1;
        u8 tail[0x10];
    } fields;
} DispatchRecord;
typedef union {
    u128 alignment;
    struct {
        f32 x, y, z, w;
        f32 color[4];
        u8 pad20[8];
        f32 sx, sy;
        s32 draw_mode;
        s16 glyph, subindex;
        u8 tail[8];
    } fields;
} DispatchAction;

typedef char DispatchOffsets[
    sizeof(DispatchRecord)==0x60 && sizeof(DispatchAction)==0x40 &&
    offsetof(DispatchRuntime,texture)==0xED8 && offsetof(DispatchRuntime,resources)==0xEDC &&
    offsetof(DispatchDisplay,time)==0x1C && offsetof(DispatchDisplay,source_x)==0x30 ? 1:-1];

extern DispatchRuntime *D_0046FDFC;
extern u8 *D_00470570;
extern const DispatchColor D_0044FA50;
extern const void *D_00470704;
extern u32 D_0047070C, D_00470708, D_00470238;
extern s32 find_character_animation_scale_key_index(s32);
extern void set_render_dispatch_mode(s32);
extern void set_resource_translation_context(const void *, u32);
extern void FUN_0021d6c0(s32, f32, f32);
extern void push_render_state_record(const void *);
extern void pop_render_state_record(void);
extern void build_and_dispatch_render_records_from_source_graph(void *, s32, f32);
extern void build_render_record_from_timeline(void *, void *, f32);
extern void render_record_if_active(void *);
extern s32 FUN_0021c460(s32);
extern void *memset_001258f8(void *,s32,u32);
extern f32 FUN_00253fc0(const void *, void *);
extern s32 FUN_0023f3f0(void *, s32, const void *, s32);
extern s32 FUN_001c7570(s32,s32);
extern void scale_vector4(f32,f32 *,const f32 *);
extern void FUN_00253e60(const void *,void *);
extern void FUN_00253ba0(const void *,void *);
extern void FUN_002538e0(const void *,void *);
extern void FUN_0021e420(DispatchDisplay *);
extern void FUN_0021e250(DispatchDisplay *);
extern void emit_tiled_quad_packet(s32,const void *,s32,s32,s32,f32);
extern void FUN_00224480(void *);

static inline const void *dispatch_action_asset(DispatchRuntime *runtime,s32 character)
{
    return runtime->asset_slots[character];
}

#define RENDER_RESOURCE() do {                                      \
    const DispatchTexture *image = runtime->texture;                 \
    D_00470704 = image;                                               \
    D_0047070C = 0x04040000;                                          \
    D_00470708 = 0;                                                   \
    set_resource_translation_context(image,0x04040000);               \
} while (0)
#define WHITE(c) do { (c)[0]=1.0f; (c)[1]=1.0f; (c)[2]=1.0f; (c)[3]=1.0f; } while (0)

void FUN_0021e740(DispatchDisplay *display)
{
    DispatchRecord record;
    DispatchAction action;
    DispatchColor first_scaled;
    DispatchColor second_scaled;
    DispatchRuntime *runtime;
    s32 character;
    s32 shown;
    s32 i;
    s32 state;
    f32 width;
    f32 height;

    runtime = D_0046FDFC;
    {
        s32 preferred = runtime->selected_character;
        s32 selected;
        if (preferred != -1) selected = preferred;
        else selected = runtime->fallback_character;
        character = (s16)selected;
    }
    find_character_animation_scale_key_index(character);
    width = 550.0f;
    height = 410.0f;
    set_render_dispatch_mode(1);
    state = display->phase;
    switch (state) {
    case 4: goto static_scene;
    default: goto animate;
    }
static_scene:
    RENDER_RESOURCE();
    D_00470238 = 0;
    FUN_0021d6c0(0,width,height);
    set_render_dispatch_mode(0);
    push_render_state_record(0);
    build_and_dispatch_render_records_from_source_graph(runtime->resources->graphs[0],1,display->time);
    pop_render_state_record();
    set_render_dispatch_mode(1);
    push_render_state_record(0);
    build_render_record_from_timeline(runtime->resources->timelines[17],&record,0.0f);
    pop_render_state_record();
    i = 0;
    goto panel_test;
panel:
    render_record_if_active(&record);
    ++i;
    record.fields.y += 56.0f;
panel_test:
    if (i < 6)
        goto panel;
    if (FUN_0021c460(character) == 0)
        i = 2;
    else
        i = 3;
    push_render_state_record(0);
    build_render_record_from_timeline(runtime->resources->timelines[i],&record,0.0f);
    pop_render_state_record();
    record.fields.y -= (205.0f + record.fields.top) - 5.0f;
    render_record_if_active(&record);

    if (display->row_count == 0) {
        memset_001258f8(&action,0,sizeof(action));
        action.fields.x = 66.0f;
        action.fields.glyph = 0;
        action.fields.y = 76.0f;
        action.fields.subindex = 0;
        action.fields.z = 0.0f;
        action.fields.w = 1.0f;
        action.fields.draw_mode = 8;
        WHITE(action.fields.color);
        FUN_00253fc0(dispatch_action_asset(runtime,character),&action);
    } else {
        shown = 0;
        i = 0;
        goto list_test;
list_row:
        {
            s32 frame, classification;
            f32 row_y;
            set_render_dispatch_mode(0);
            set_render_dispatch_mode(1);
            row_y = 75.0f + 56.0f * (f32)shown;
            if (display->row_count < 7)
                frame = i;
            else {
                frame = display->first_row + i;
                if (frame >= display->row_count)
                    frame -= display->row_count;
            }
            memset_001258f8(&action,0,sizeof(action));
            FUN_0023f3f0(&action,character,dispatch_action_asset(runtime,character),frame);
            if (display->selected_row == shown) {
                action.fields.color[0] = 1.0f;
                action.fields.color[1] = 0.6f;
                action.fields.color[2] = 0.2f;
                action.fields.color[3] = 1.0f;
                RENDER_RESOURCE();
                D_00470238 = 0;
                push_render_state_record(0);
                build_render_record_from_timeline(runtime->resources->timelines[27],&record,0.0f);
                pop_render_state_record();
                record.fields.y += 56.0f * (f32)shown;
                render_record_if_active(&record);
            } else {
                WHITE(action.fields.color);
            }
            classification = FUN_001c7570(character,action.fields.glyph);
            switch (classification) {
            case 0: goto next_row;
            case 1: {
                scale_vector4(0.5f,first_scaled.values,action.fields.color);
                {
                    f32 *dst = action.fields.color;
                    const f32 *src = first_scaled.values;
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf1,0(src)
                        sqc2 vf1,0(dst)
                    }
                }
                break;
            }
            }
            action.fields.x = 66.0f;
            action.fields.y = 76.0f + 56.0f * (f32)i;
            action.fields.draw_mode = 8;
            FUN_00253fc0(dispatch_action_asset(runtime,character),&action);
            WHITE(action.fields.color);
            if (classification == 1) {
                scale_vector4(0.5f,second_scaled.values,action.fields.color);
                {
                    f32 *dst = action.fields.color;
                    const f32 *src = second_scaled.values;
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf1,0(src)
                        sqc2 vf1,0(dst)
                    }
                }
            }
            action.fields.x = 56.0f;
            action.fields.y += 26.0f;
            action.fields.draw_mode = 8;
            FUN_00253e60(dispatch_action_asset(runtime,character),&action);
            action.fields.x = 520.0f;
            action.fields.y = row_y;
            WHITE(action.fields.color);
            action.fields.draw_mode = 9;
            FUN_00253ba0(dispatch_action_asset(runtime,character),&action);
            action.fields.x = 56.0f;
            action.fields.y = row_y;
            action.fields.z = 0.0f;
            action.fields.w = 1.0f;
            WHITE(action.fields.color);
            action.fields.sx = 0.68f;
            action.fields.sy = 0.68f;
            action.fields.draw_mode = 0x6A;
            FUN_002538e0(dispatch_action_asset(runtime,character),&action);
            ++shown;
        }
next_row:
        ++i;
list_test:
        if (shown < display->row_count && shown < 6)
            goto list_row;
    }
    set_render_dispatch_mode(0);
    set_render_dispatch_mode(1);
    FUN_0021e420(display);
    FUN_0021e250(display);

    if (*(s16 *)(D_00470570 + 0x7E2) == 3) {
        f32 offset_x;
        RENDER_RESOURCE();
        D_00470238 = 0;
        push_render_state_record(0);
        build_render_record_from_timeline(runtime->resources->timelines[22], &record, 0.0f);
        pop_render_state_record();
        {
            const DispatchTexture *image = runtime->texture;
            s32 glyph = record.fields.glyph;
            const s32 *offsets = (const s32 *)(image->offset_table + (u32)image);
            const DispatchImage *sprite = (const DispatchImage *)((const u8 *)image + offsets[glyph - image->first_glyph]);
            record.fields.u0 = 0.5f;
            record.fields.u1 = (f32)sprite->width - 0.5f;
            record.fields.v0 = 0.5f;
            record.fields.v1 = (f32)sprite->height - 0.5f;
            record.fields.left = (f32)(-sprite->width);
            record.fields.top = (f32)(-sprite->height) / 2.0f;
            record.fields.bottom = (f32)sprite->height / 2.0f;
            offset_x = (f32)sprite->width;
            render_record_if_active(&record);
        }
        push_render_state_record(0);
        build_render_record_from_timeline(runtime->resources->timelines[23], &record, 0.0f);
        pop_render_state_record();
        {
            const DispatchTexture *image = runtime->texture;
            s32 glyph = record.fields.glyph;
            const s32 *offsets = (const s32 *)(image->offset_table + (u32)image);
            const DispatchImage *sprite = (const DispatchImage *)((const u8 *)image + offsets[glyph - image->first_glyph]);
            record.fields.u0 = 0.5f;
            record.fields.u1 = (f32)sprite->width - 0.5f;
            record.fields.v0 = 0.5f;
            record.fields.v1 = (f32)sprite->height - 0.5f;
            record.fields.left = (f32)(-sprite->width);
            record.fields.top = (f32)(-sprite->height) / 2.0f;
            record.fields.bottom = (f32)sprite->height / 2.0f;
            record.fields.x -= offset_x;
            render_record_if_active(&record);
        }
    }
    if (runtime->flags & 2) {
        {
            f32 alpha = 1.0f;
            DispatchColor color_main = D_0044FA50;
            if (alpha < 0.0f) alpha = 0.0f;
            if (!(alpha <= 1.0f)) alpha = 1.0f;
            color_main.values[3] *= alpha;
            emit_tiled_quad_packet(0x902, &color_main, -1, 0x44, 0, 0.0f);
            FUN_00224480(display);
        }
    }
    goto done;
animate:
    if (state == 3) {
        f32 fraction = display->time / 8.0f;
        width = display->source_x + fraction * (width - display->source_x);
        height = display->source_y + fraction * (height - display->source_y);
    } else {
        f32 fraction = (8.0f - display->time) / 8.0f;
        width = display->source_x + fraction * (width - display->source_x);
        height = display->source_y + fraction * (height - display->source_y);
    }
    FUN_0021d6c0(0,width,height);
    if (runtime->flags & 2) {
        {
            f32 alpha = 1.0f;
            DispatchColor color_animate = D_0044FA50;
            if (alpha < 0.0f) alpha = 0.0f;
            if (!(alpha <= 1.0f)) alpha = 1.0f;
            color_animate.values[3] *= alpha;
            emit_tiled_quad_packet(0x902, &color_animate, -1, 0x44, 0, 0.0f);
            FUN_00224480(display);
        }
    }
done:
    set_render_dispatch_mode(0);
}
