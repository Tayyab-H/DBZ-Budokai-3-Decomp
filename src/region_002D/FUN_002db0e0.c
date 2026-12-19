#include "m2c_prelude.h"
void FUN_00143d60(s32,s32,s32,s32);
void FUN_00143f20(s32,s32,f32);
void FUN_002b5fd0(u64,s32);
void FUN_002ddd40(void);
void adjust_gs_display_origin(s32,s32);
extern u8 *D_00470934;
extern u16 D_00492FCC[], D_00492FCE[], D_0049302C[], D_00493084[], D_00493086[], D_004930E4[];
typedef struct { u8 pad[0x1e]; s16 x,y; s32 a,b; } Display;
extern u8 D_004E05DC[];
extern f32 D_004E0614[];
extern void FUN_002d4cf0(void), FUN_002d5d70(void), FUN_002d9de0(void);
void FUN_002db0e0(void) {
    u8 *state;
    s32 held, mode;
    Display *d;
    u32 buttons;
    d = (Display *)D_004E05DC;
    state = D_00470934;
    buttons = *D_00492FCE | *D_00493086;
    held = (*D_00492FCC | *D_0049302C) | (*D_00493084 | *D_004930E4);
    if (buttons & 1) {
        FUN_002b5fd0((u64)0x400010 << 32, 3);
        return;
    }
    mode = *D_00492FCC | *D_00493084;
    if (mode & 0x2000) {
        mode = 1;
        if (held & 0x800) mode = 5;
        if (held & 0x10) {
            if (d->b > -320) d->b -= mode;
        } else if ((held & 0x40) && d->b < 450) {
            d->b += mode;
        }
        if (held & 0x20) {
            if (d->a < 960) d->a += mode;
        } else if ((held & 0x80) && d->a > -960) {
            d->a -= mode;
        }
    } else if (mode & 0x8000) {
        if (held & 0x20) {
            if (d->x < 635) d->x += 5;
        } else if ((held & 0x80) && d->x > -635) {
            d->x -= 5;
        }
        if (held & 0x10) {
            if (d->y > -25) d->y--;
        } else if ((held & 0x40) && d->y < 25) {
            d->y++;
        }
        adjust_gs_display_origin(d->x,d->y);
    }
    if (buttons & 8) {
        Display *reset = (Display *)&D_004E05DC;
        reset->x = 0;
        reset->y = 0;
        reset->a = 0;
        reset->b = 0;
        adjust_gs_display_origin(d->x,d->y);
    }
    if (buttons & 0x1000) {
        FUN_00143f20(0,0,*D_004E0614);
        if (!(*D_004E0614 <= 0.0f)) FUN_00143d60(0,0,3,0);
        *(s32 *)(state+0x388)=0;
        *(void (**)(void))(state+0x34c)=FUN_002d9de0;
        FUN_002ddd40();
        *(s32 *)(state+0x39c)=0;
        *(s32 *)(state+0x398)=0;
        *(void (**)(void))(state+0x370)=FUN_002d5d70;
        *(void (**)(void))(state+0x374)=FUN_002d4cf0;
    }
}
