#include "m2c_prelude.h"
typedef struct { float x,y,z,w; } Vec;
void FUN_0021d6c0(s32, float, float);
void FUN_0021dcf0(void *);
void FUN_0021e740(void *);
void FUN_00221950(void *);
void FUN_002cfc50(void);
void emit_tiled_quad_packet(s32, void *, s32, s32, s32, float);
void set_render_dispatch_mode(s32);
extern Vec D_0044F720;
typedef struct { s32 a; s32 mode; s32 c; } TableEntry;
extern TableEntry D_0044F810[];
typedef union {u128 alignment;f32 f[4];} QuadColor;
extern const QuadColor D_0044FA50;
extern u8 *D_0046FDFC;
extern Vec *D_0046FE10[2];
extern TableEntry **D_0046FE18[2];
extern u8 *D_00470570;
extern s32 D_0058BB38[], D_0058BB40[];
static inline Vec *get_v(u8 *p) {
    return (*(s16 *)(p+0xE42) == -1 && !*(s16 *)(p+0xE46)) ? &D_0044F720 : &D_0046FE10[*(s16 *)(p+0xE46)][*(s16 *)(p+0xDF0)];
}
static inline TableEntry *get_table(u8 *p) {
    return (*(s16 *)(p+0xE42) == -1 && !*(s16 *)(p+0xE46)) ? D_0044F810 : D_0046FE18[*(s16 *)(p+0xE46)][*(s16 *)(p+0xDF0)];
}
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

void FUN_00221110(u8 *arg0)
{
    u8 *record=*(u8 **)(arg0+0x30);
    u8 *context=D_0046FDFC;
    Vec *v=get_v(D_0046FDFC);
    TableEntry *table=get_table(context);
    f32 z=v->z;
    f32 w=v->w;
    f32 time;
    if (*(s8 *)(D_00470570+0x8975)==1) FUN_002cfc50();
    if (!D_0058BB38[0] || D_0058BB40[0]) {
        time=*(f32*)(record+0x20);
        draw_idle_overlay(time);
        return;
    }
    set_render_dispatch_mode(1);
    if (table[*(s16 *)(record+8)].mode!=1 || *(s16 *)(context+0xE42)==-1) {
        FUN_0021d6c0(0,z,w);
        FUN_00221950(record);
        if (!(*(s32 *)(context+0xE30)&2)) draw_full_overlay(1.0f);
        FUN_0021dcf0(record);
    } else {
        if (!(*(s32 *)(context+0xE30)&2)) draw_full_overlay(1.0f);
        FUN_0021e740(record);
    }
    time=*(f32*)(record+0x20);
    draw_idle_overlay(time);
    set_render_dispatch_mode(0);
}
