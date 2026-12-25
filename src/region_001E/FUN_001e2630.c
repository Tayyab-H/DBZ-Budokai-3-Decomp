#include "m2c_prelude.h"

typedef struct { u8 b[16]; } __attribute__((aligned(16))) Q;

typedef union { Q q[3]; struct { u8 pad[0x10]; s32 actor; s32 pad2; s16 selection; u8 pad3[0x16]; } fields; } CollisionEvent;
typedef struct { s32 actor, flag, time, reserved; } AnimationEvent;
typedef struct { s8 a, value; u8 pad[18]; } SelectorRecord;

extern u8 *D_00470570;
extern void FUN_00226030(s32,void *);
extern void FUN_00243de0(s32,void *);
extern void FUN_00246da0(void *);
extern s32 count_character_animation_selector_matches(s32,s32);
extern void select_character_animation_variant(u8 *,s32);
extern s32 apply_character_health_delta(void *,s32,u32);
extern void apply_character_animation_mode_three_adjustment(void *);
extern void FUN_001d7cc0(u8 *,s32);
extern void dispatch_character_state_action(void *,s32);

void FUN_001e2630(u8 *p)
{
    u8 *battle = D_00470570;
    u8 *actors = battle + 0x830;
    AnimationEvent completion;
    AnimationEvent event;
    CollisionEvent collision;
    s32 mode = *(s32 *)(p+0x1cfc);

    if (mode == 0x2a) {
        if (mode == 0x2a) {
            *(s32 *)(p+0x1a4c) = 0;
            *(s32 *)(p+0x1a50) = 0;
            if (*(s32 *)(p+0x1db8) != 0) {
                f32 duration;
                select_character_animation_variant(p+0x650, 0);
                event.actor = *(s32 *)(p+0x1350);
                event.flag = 0;
                if (**(s16 **)(p+0xbb0) != 0 && count_character_animation_selector_matches(0,0x1b) > 0)
                    duration = 0.0f;
                else
                    duration = (f32)(((SelectorRecord *)(*(u8 **)(p+0x1cf8)+0xdc))[*(s32 *)(p+0xba4)].value * 1000);
                event.time = (s32)duration;
                FUN_00226030(8,&event);
                collision.fields.actor = *(s32 *)(p+0x1350);
                collision.fields.selection = *(s32 *)(p+0xba4);
                FUN_00243de0(1,&collision);
            }
            FUN_00246da0(p);
            completion.actor = *(s32 *)(p+0x1350);
            completion.flag = 0;
            FUN_00226030(0x33,&completion);
        }
        apply_character_health_delta(p,(s32)*(f32 *)(p+0x17c0),0xc00);
        {
            u8 *current_battle = D_00470570;
            if (*(s32 *)(current_battle+0x88f8)==4) {
                s32 i;
                u8 *row;
                i=0;
                if (i<*(s32 *)(current_battle+0x88d8)) {
                    row=current_battle;
                    while (1) {
                    if (*(s8 *)(row+0x2828) != -1)
                        *(s8 *)(row+0x2828) = 2;
                        row+=0x2020;
                        if (++i>=*(s32 *)(current_battle+0x88d8)) break;
                    }
                }
            }
        }
        *(s8 *)(p+0x183f) = -1;
        *(s32 *)(p+0x1840) = 0;
        apply_character_animation_mode_three_adjustment(p);
        FUN_001d7cc0(p,0);
        *(f32 *)(p+0xc9c) = 1.0f;
        if (*(s8 *)(p+0x1ff8) == -1) {
            s32 i;
            *(s16 *)(p+0xcb4) = 1;
            *(s8 *)(p+0x1ff9) = 1;
            *(s32 *)(p+0xb70) = 0x100;
            dispatch_character_state_action(p,0xf);
            *(s8 *)(battle+0x8aaf) = 0;
            *(s8 *)(p+0xcbd) = 1;
            *(s8 *)(p+0x2004) = 0;
            for(i=0;i<*(s32 *)(battle+0x88d8);i++,actors+=0x2020) {
                if (*(s8 *)(actors+0x1ff8) != -1)
                    *(s8 *)(actors+0x1ff8) = 0;
            }
        } else if (*(s8 *)(p+0x1ff8) == 2) {
            *(s16 *)(p+0xcb4) = 0;
            *(s16 *)(p+0x181e) = 0;
            *(s32 *)(p+0x1814) = 0;
            *(s32 *)(p+0x1810) = 0;
            dispatch_character_state_action(p,0x10);
            *(s8 *)(p+0x1ff8) = 2;
            *(s8 *)(p+0x2004) = 1;
            *(s8 *)(p+0xcbd) = 0;
        }
    }
}
