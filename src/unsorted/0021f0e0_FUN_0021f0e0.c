#include "m2c_prelude.h"

typedef union {
    u128 alignment;
    f32 f[4];
} QuadColor;

extern const QuadColor D_0044FA50;
extern const f32 D_0044F768;
extern u8 *D_0046FDFC, *D_00470570;
extern s32 D_0058BB38[], D_0058BB40[];
extern void FUN_002cfc50(void);
extern void FUN_0021d6c0(s32, f32, f32);
extern void FUN_0021f740(void *);
extern void FUN_0021dcf0(void *);
extern void FUN_0021e740(void *);
extern void emit_tiled_quad_packet(s32, const void *, s32, s32, s32, f32);

static inline void draw_full_overlay(f32 alpha)
{
    QuadColor color = D_0044FA50;
    color.f[3] *= alpha;
    emit_tiled_quad_packet(0x902, &color, -1, 0x44, 0, 0.0f);
}
static inline void draw_idle_overlay(f32 elapsed)
{
    if (!(elapsed < 18000.0f)) {
        f32 alpha = (elapsed - 18000.0f) / 8.0f;
        QuadColor color = D_0044FA50;
        if (alpha < 0.0f)
            alpha = 0.0f;
        if (!(alpha <= 1.0f))
            alpha = 1.0f;
        color.f[3] *= alpha;
        emit_tiled_quad_packet(0x902, &color, -1, 0x44, 0, 0.0f);
    }
}

void FUN_0021f0e0(u8 *task)
{
    u8 *scene = D_0046FDFC;
    u8 *payload = *(u8 **)(task + 0x30);
    f32 y = D_0044F768;
    s32 effect = *(s8 *)(D_00470570 + 0x8975);
    s16 page;
    if (effect == 1)
        FUN_002cfc50();
    if (*D_0058BB38 == 0 || *D_0058BB40 != 0) {
        draw_idle_overlay(*(f32 *)(payload + 0x20));
        return;
    }
    page = *(s16 *)(payload + 0x8);
    if (page == 10 || page == 9) {
        FUN_0021d6c0(0, y, 340.0f);
        FUN_0021f740(payload);
        if (!(*(s32 *)(scene + 0xE30) & 2))
            draw_full_overlay(1.0f);
        FUN_0021dcf0(payload);
    }
    if (*(s16 *)(payload + 0x8) == 8) {
        if (!(*(s32 *)(scene + 0xE30) & 2))
            draw_full_overlay(1.0f);
        FUN_0021e740(payload);
    }
    draw_idle_overlay(*(f32 *)(payload + 0x20));
}
