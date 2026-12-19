#include "m2c_prelude.h"

void advance_character_frame_state_with_unit_scale(u8 *, int);
void record_character_animation_status_event(int, u8 *);
void scale_vector4(void *, void *, float);
void update_character_contact_query_state(u8 *, int);
extern struct { void (*callback)(u8 *); char padding[32]; } D_004684C0;
extern u8 *D_00470570;

void FUN_001b8500(u8 *arg0)
{
    float sp30[4];
    float temp_f20 = *(float *)(D_00470570 + 0x88F0) * *(float *)(arg0 + 0xC9C);
    float elapsed;
    s32 active;
    s32 limit;
    advance_character_frame_state_with_unit_scale(arg0, 0);
    elapsed = *(float *)(arg0 + 0x182C) - *(float *)(arg0 + 0x1830);
    active = *(s32 *)(arg0 + 0xC64);
    limit = *(s32 *)(arg0 + 0xC5C);
    if (active && elapsed < (float)limit) {
        *(s8 *)(arg0 + 0x2004) = 1;
        *(s8 *)(arg0 + 0x1FFB) = 1;
        *(s16 *)(arg0 + 0xCB6) = 0;
        *(s8 *)(arg0 + 0x2006) = 0;
        D_004684C0.callback(arg0);
        record_character_animation_status_event(1, arg0);
    } else {
        u8 *dst;
        u8 *src;
        scale_vector4(sp30, arg0 + 0xD0, temp_f20);
        dst = arg0 + 0x40;
        src = (u8 *)sp30;
        /* VU0 macro code */
        asm {
            lqc2 vf1, 0(dst)
            lqc2 vf2, 0(src)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(dst)
        }
        update_character_contact_query_state(arg0, 0);
        *(float *)(arg0 + 0x44) = *(float *)(arg0 + 0x1844);
        *(float *)(arg0 + 0x1830) += temp_f20;
    }
}
