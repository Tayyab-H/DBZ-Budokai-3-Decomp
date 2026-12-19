#include "m2c_prelude.h"
s32 FUN_00143d60(s32, s32, s32, s32 *);
s32 FUN_00143f20(s32,s32,f32);
void FUN_002b5fd0(u64, u8);
void FUN_002ddd40(void);
void store_render_scalar_scaled_by_255(f32);
extern u8 *D_00470934;
extern u16 D_00492FCC[], D_00492FCE[], D_0049302C[], D_00493084[], D_00493086[], D_004930E4[];
typedef struct Settings { u8 pad[0x2C]; s16 selection; u8 pad2[2]; f32 values[3]; } Settings;
extern Settings D_004E05DC[];
extern f32 D_004E0614[];
extern void FUN_002d5570(void), FUN_002d5d70(void), FUN_002d9de0(void);
void FUN_002db3b0(void)
{
    u8 *state;
    Settings *display;
    u32 buttons, held;
    f32 value;

    display = D_004E05DC;
    state = D_00470934;
    buttons = *D_00492FCE | *D_00493086;
    held = (*D_00492FCC | *D_0049302C) | (*D_00493084 | *D_004930E4);
    if (buttons & 1) {
        FUN_002b5fd0(0x0040000020000000ULL, 3);
        return;
    }
    if (held & 0x10) {
        *(s16 *)(state+0x418) -= 1;
        if (*(s16 *)(state+0x418) < 0) {
            *(s16 *)(state+0x418) = 0;
        }
        value = *(s16 *)(state+0x418) ? (f32)*(s16 *)(state+0x418) : 1.0f;
        display->selection = (s16)(s32)value;
        store_render_scalar_scaled_by_255((f32)display->selection);
    } else if (held & 0x40) {
        *(s16 *)(state+0x418) += 1;
        if (*(s16 *)(state+0x418) > 0x80) {
            *(s16 *)(state+0x418) = 0x80;
        }
        value = *(s16 *)(state+0x418) ? (f32)*(s16 *)(state+0x418) : 1.0f;
        display->selection = (s16)(s32)value;
        store_render_scalar_scaled_by_255((f32)display->selection);
    }
    if (buttons & 8) {
        Settings *reset = (Settings *)&D_004E05DC;
        value = 26.0f;
        *(s16 *)(D_00470934+0x418) = 26;
        reset->selection = (s16)(s32)value;
        store_render_scalar_scaled_by_255((f32)reset->selection);
    }
    if (buttons & 0x1000) {
        FUN_00143f20(0,0,*D_004E0614);
        if (!(*D_004E0614 <= 0.0f)) FUN_00143d60(0,0,3,0);
        *(f32 *)(state+0x388)=0.0f;
        *(void (**)(void))(state+0x34c)=FUN_002d9de0;
        FUN_002ddd40();
        *(s32 *)(state+0x39c)=0;
        *(s32 *)(state+0x398)=0;
        *(void (**)(void))(state+0x370)=FUN_002d5d70;
        *(void (**)(void))(state+0x374)=FUN_002d5570;
    }
}
