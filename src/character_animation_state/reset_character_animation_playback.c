#include "m2c_prelude.h"
typedef struct S0 {
    u8 pad0[0x524];
    u8 * f524;
    u8 pad1[0x10];
    u8 *f538;
    u8 pad2[0xC8];
    s32 f604;
    f32 f608;
    s32 f60C;
    f32 f610;
    s32 f614;
    s32 f618;
    u8 pad3[0xC];
    f32 f628;
    u8 pad4[0x4];
    f32 f630;
    u8 pad5[0x8];
    f32 f63C;
    u8 pad6[0x10];
    s32 f650;
} S0;  /* arg0 */
typedef struct S1 {
    u8 pad0[0x180];
    u8 * f180;
    u8 *f184;
    u8 *f188;
    u8 *f18C;
    u8 * f190;
    u8 * f194;
    u8 * f198;
    u8 * f19C;
    s32 f1A0;
    u8 pad1[0x4];
    s8 f1A8;
    s8 f1A9;
    s8 f1AA;
    s8 f1AB;
    s8 f1AC;
    s8 f1AD;
    s8 f1AE;
    s8 f1AF;
    s8 f1B0;
    u8 pad2[0x3];
    f32 f1B4;
    s32 f1B8;
    f32 f1BC;
    u8 pad3[0x4];
    s16 f1C4;
    u8 pad4[0x7E];
    s32 f244;
} S1;  /* temp_s0 */
typedef struct S2 {
    u8 pad0[0x4];
    s32 f4;
} S2;  /* ((S0 *) (arg0))->f524 */
typedef struct S3 {
    u8 pad0[0x46C];
    u8 * f46C;
} S3;  /* ((((temp_a0 >> 0x10) - 1) * 4) + ((S0 *) (arg0))->f538) */
typedef struct S4 {
    u8 pad0[0x14];
    u8 *f14;
} S4;  /* ((S3 *) (((((temp_a0 >> 0x10) - 1) * 4) + ((S0 *) (arg0))->f */
typedef struct S5 {
    u8 pad0[0x8];
    s32 f8;
} S5;  /* (((temp_a0 & 0xFFFF) * 0x10) + ((S4 *) (((S3 *) (((((temp_a0 */

void select_character_animation_sequence(void *);
void update_character_animation_event_records(void *, void *, f32);

void reset_character_animation_playback(S0 *arg0) {
    f32 temp_f1;
    s32 temp_a0;
    u8 *temp_a3;
    s32 temp_a3_2;
    s32 var_v1;
    u8 *temp_a2;
    S1 *temp_s0;

    temp_s0 = (S1 *) (((u8 *) arg0) + 0x2D0);
    select_character_animation_sequence(arg0);
    arg0->f608 = 0.0f;
    arg0->f650 = 0;
    arg0->f628 = 0.0f;
    arg0->f630 = 0.0f;
    temp_a3 = ((u8 *) temp_s0) + 0x90;
    arg0->f63C = 0.0f;
    temp_a3 = (((u8 *) temp_s0) + 0x90);
    temp_s0->f1C4 = 0;
    temp_a2 = ((u8 *) temp_s0) + 0xC0;
    temp_s0->f1BC = -1.0f;
    temp_s0->f1B4 = 1.0f;
    temp_a0 = 0;
    temp_s0->f1B8 = 0;
    temp_s0->f1AE = 0;
    temp_s0->f1AF = 0;
    temp_s0->f1B0 = 0;
    temp_s0->f1A8 = 0;
    temp_s0->f1A0 = 0;
    temp_s0->f180 = temp_s0;
    temp_s0->f184 = ((u8 *) temp_s0) + 0x30;
    temp_s0->f188 = ((u8 *) temp_s0) + 0x60;
    temp_s0->f18C = temp_a3;
    temp_s0->f190 = temp_a2;
    temp_s0->f194 = (u8 *) (((u8 *) temp_s0) + 0xF0);
    temp_s0->f198 = (u8 *) (((u8 *) temp_s0) + 0x120);
    temp_s0->f19C = (u8 *) (((u8 *) temp_s0) + 0x150);
    temp_s0->f1A9 = 0;
    temp_s0->f1AA = 0;
    temp_s0->f1AB = 0;
    temp_s0->f1AC = 0;
    temp_s0->f1AD = 0;
    temp_s0->f244 = 0;
    update_character_animation_event_records(temp_s0, arg0->f524, 0.0f);
    temp_s0->f1BC = -1.0f;
    temp_f1 = temp_s0->f1B4;
    var_v1 = 8;
    if (!(temp_f1 <= 1.0f)) {
        arg0->f608 = temp_f1;
        arg0->f628 = (f32) temp_s0->f1B4;
        arg0->f630 = (f32) temp_s0->f1B4;
        arg0->f63C = (f32) temp_s0->f1B4;
        update_character_animation_event_records(temp_s0, arg0->f524, arg0->f608);
        temp_s0->f1BC = (f32) (arg0->f608 - 1.0f);
    }
    {
        S2 *descriptor = (S2 *)arg0->f524;
        s32 key = arg0->f604;
        u8 *table = arg0->f538;
        s32 limit;
        s32 hi = (arg0->f604 >> 16) - 1;
        u32 lo = ((u32) arg0->f604) & 0xffffu;
        u8 *row = ((u8 **)(table + 0x46c))[hi];
        u8 *entries = *(u8 **)(row + 0x14);
        s32 length = *((s32 *) ((lo * 16) + (entries + var_v1)));
        limit = descriptor->f4;
        if (limit > 0 && limit < length)
            length = limit;
        var_v1 = length;
    arg0->f60C = var_v1;
    }
    arg0->f610 = (f32) ((f32) var_v1 - arg0->f608);
    arg0->f614 = 0;
    arg0->f618 = 0;
}


