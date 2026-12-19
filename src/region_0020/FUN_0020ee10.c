#include "m2c_prelude.h"

extern void update_mapped_short_track_values(void *, s32, f32);
extern s8 D_004703F4;
extern u8 *D_00470570;
extern u8 D_00568C90[];

s32 FUN_0020ee10(s32 arg0, s32 arg1)
{
    u8 *p = D_00568C90 + arg0 * 0x2140;
    f32 limit = *(f32 *)(p + 0x210C) - 1.0f;
    f32 rate;
    s32 paused;
    if (D_00470570) {
        paused = *(s32 *)(D_00470570 + 0x88EC);
    } else {
        paused = 0;
    }
    if (paused) return 0;
    if (*(s32 *)(p + 0x20EC) & 0x10) {
        *(f32 *)(p + 0x2104) += *(f32 *)(p + 0x2110);
    } else {
        if (D_00470570) {
            rate = *(f32 *)(D_00470570 + 0x88F0);
        } else {
            rate = D_004703F4 != 3 ? 1.0f : 1.2f;
        }
        *(f32 *)(p + 0x2104) += *(f32 *)(p + 0x2110) * rate;
    }
    if (*(f32 *)(p + 0x2104) < 0.0f) {
        *(f32 *)(p + 0x2104) = 0.0f;
    }
    if (!(*(f32 *)(p + 0x2104) <= limit)) {
        if (arg1) {
            *(f32 *)(p + 0x2104) -= limit;
        } else {
            *(f32 *)(p + 0x2104) = limit;
        }
        arg1 = 1;
    } else {
        arg1 = 0;
    }
    update_mapped_short_track_values(p + 0xA0, *(s32 *)(p + 0x2114), *(f32 *)(p + 0x2104));
    return arg1;
}
