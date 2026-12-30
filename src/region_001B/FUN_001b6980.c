#include "m2c_prelude.h"

void advance_character_frame_state_with_unit_scale(void *, s32);
void set_character_render_scalar_disabled(void *);
void record_character_animation_status_event(s32, void *);
u32 advance_pseudorandom_state(s32);
void dispatch_character_action_callback(s32, void *);
void add_character_status_property_value(void *, s32, s32);
extern void (*D_004684D8[])(void *);
extern void (*D_00468460[])(void *);

#define H(o) (*(s16 *)(p + (o)))
#define W(o) (*(s32 *)(p + (o)))
#define F(o) (*(f32 *)(p + (o)))
#define B(o) (*(s8 *)(p + (o)))
#define PARTNER_H(o) (*(s16 *)(*(s8 **)(p + 0x1354) + (o)))

void FUN_001b6980(void *arg0)
{
    s8 *p = arg0;

    advance_character_frame_state_with_unit_scale(arg0, 0);
    switch (H(0xCB4)) {
    case 0: {
        f32 t = F(0xCB8) / 60.0f;
        u8 *position;
        u8 *goal;
        s32 weight_bits;
        f32 weight;
        t = t < 1.0f ? t : 1.0f;
        weight = t * t;
        position = (u8 *)(p + 0x40);
        goal = (u8 *)(p + 0x100);
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(position)
            lqc2 vf2, 0(goal)
            mfc1 weight_bits, weight
            nop
            qmtc2 weight_bits, vf3
            vsub.xyz vf2, vf2, vf1
            vaddax.xyz acc, vf1, vf0x
            vmaddx.xyz vf1, vf2, vf3x
            sqc2 vf1, 0(position)
        }
        if (!(F(0xCB8) <= 60.0f))
            H(0xCB4) = 1;
        break;
    }
    case 1: {
        u8 *to = (u8 *)(p + 0x40);
        u8 *from = (u8 *)(p + 0x100);
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(from)
            sqc2 vf1, 0(to)
        }
        if (PARTNER_H(0xCAC) != 0x1D) {
            set_character_render_scalar_disabled(arg0);
            H(0xCB4) = 3;
        }
        break;
    }
    case 2: {
        s16 kind = PARTNER_H(0xCAC);
        if (kind != 0x1D && kind != 0x1E) {
            set_character_render_scalar_disabled(arg0);
            H(0xCB4) = 3;
        }
        H(0x1A34) = H(0x1A34) + 1;
        if (H(0x1A34) % 8 == 7) {
            if (H(0x1A34) < 300) {
                H(0x1A38) = H(0x1A38) + H(0x1A36);
                H(0x1A36) = 0;
            } else {
                s16 mine = H(0x1A38);
                s16 other = PARTNER_H(0x1A38);
                if (other < mine) {
                    H(0x1A38) = mine + 10;
                } else if (mine < other) {
                    B(0x2004) = 1;
                    B(0x1FFB) = 1;
                    H(0xCB6) = 0;
                    B(0x2006) = 0;
                    D_004684D8[0](arg0);
                    record_character_animation_status_event(1, arg0);
                } else {
                    H(0x1A38) = H(0x1A38) + (s16)((advance_pseudorandom_state(32) / 10) & 1);
                }
            }
        }
        break;
    }
    case 3:
        if (W(0xC64) != 0) {
            H(0xCB4) = 1;
            B(0x2004) = 1;
            B(0x1FFB) = 1;
            H(0xCB6) = 0;
            B(0x2006) = 0;
            D_00468460[0](arg0);
            record_character_animation_status_event(1, arg0);
            dispatch_character_action_callback(3, 0);
            add_character_status_property_value(arg0, 0xD, 1);
        }
        break;
    }
}
