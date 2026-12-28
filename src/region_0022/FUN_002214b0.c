#include "m2c_prelude.h"

typedef union Quad { s128 q; float f[4]; } Quad;
typedef struct TilePanelState {
    u8 reserved_00[4];
    s32 mode;
    u8 reserved_08[0x14];
    f32 transition_time;
    f32 fade_time;
    u8 reserved_24[4];
    s32 auxiliary_mode;
    f32 auxiliary_time;
} TilePanelState;
typedef struct TilePanelTask {
    u8 reserved_00[0x30];
    TilePanelState *panel;
} TilePanelTask;
typedef struct TilePanelMetrics {
    u32 field_00;
    u32 field_04;
    f32 vertical;
    f32 horizontal;
} TilePanelMetrics;

typedef char verify_tile_panel_metrics_size[(sizeof(TilePanelMetrics) == 0x10) ? 1 : -1];
void FUN_0021d6c0(s32, f32, f32);
void FUN_00221950(TilePanelState *);
void FUN_00224480(TilePanelState *);
void FUN_002cfc50(void);
void set_render_dispatch_mode(s32);
void emit_tiled_quad_packet(s32, void *, s32, s32, s32, f32);
extern const Quad D_0044FA50;
extern const TilePanelMetrics D_0044F720;
extern const TilePanelMetrics *D_0046FE10[2];
extern u8 *D_0046FDFC;
extern u8 *D_00470570;
extern s32 D_0058BB38[];

static inline const TilePanelMetrics *get_metrics(u8 *p) {
    return (*(s16 *)(p+0xE42) == -1 && !*(s16 *)(p+0xE46)) ? &D_0044F720 : &D_0046FE10[*(s16 *)(p+0xE46)][*(s16 *)(p+0xDF0)];
}
static inline void draw_tile_panel_alpha(f32 alpha) {
    Quad color = D_0044FA50;
    if (alpha < 0.0f) alpha = 0.0f;
    if (!(alpha <= 1.0f)) alpha = 1.0f;
    color.f[3] *= alpha;
    emit_tiled_quad_packet(0x902, &color, -1, 0x44, 0, 0.0f);
}

void FUN_002214b0(TilePanelTask *task) {
    TilePanelState *panel = task->panel;
    u8 *menu = D_0046FDFC;
    const TilePanelMetrics *metrics;
    f32 vertical, horizontal, alpha;
    s32 mode;

    metrics = get_metrics(D_0046FDFC);
    if (M2C_FIELD(D_00470570, s8 *, 0x8975) == 1) {
        FUN_002cfc50();
    }
    if (*D_0058BB38 == 0) {
        if (!(panel->fade_time < 18000.0f)) {
            draw_tile_panel_alpha((panel->fade_time - 18000.0f) / 8.0f);
        }
        return;
    }

    vertical = metrics->vertical;
    horizontal = metrics->horizontal;
    set_render_dispatch_mode(1);
    mode = panel->mode;
    switch (mode) {
        case 1:
            if (!(M2C_FIELD(menu, s32 *, 0xE30) & 2)) {
                draw_tile_panel_alpha(1.0f);
            }
            FUN_0021d6c0(0, vertical, horizontal);
            FUN_00221950(panel);
            if (M2C_FIELD(menu, s32 *, 0xE30) & 2) {
                draw_tile_panel_alpha(1.0f);
                FUN_00224480(panel);
            }
            break;
        default:
            if (mode == 0) {
                alpha = panel->transition_time / 8.0f;
            } else {
                alpha = (8.0f - panel->transition_time) / 8.0f;
            }
            if ((*(const u32 *)(menu + 0xE30) & 2u) == 0u) {
                draw_tile_panel_alpha(alpha);
            }
            vertical *= alpha;
            horizontal *= alpha;
            FUN_0021d6c0(0, vertical, horizontal);
            if (M2C_FIELD(menu, s32 *, 0xE30) & 2) {
                draw_tile_panel_alpha(alpha);
                FUN_00224480(panel);
            }
            break;
    }

    if (!(panel->fade_time < 18000.0f)) {
        draw_tile_panel_alpha((panel->fade_time - 18000.0f) / 8.0f);
    }
    set_render_dispatch_mode(0);
}
