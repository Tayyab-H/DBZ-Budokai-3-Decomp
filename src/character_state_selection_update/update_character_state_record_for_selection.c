#include "m2c_prelude.h"
typedef struct { u32 mask; u32 opaque; s16 slot[4]; } SlotUpdate;
typedef struct { s8 partner; u8 partner_mask; u8 own_mask; s8 first; s8 second; } VariantRule;
typedef struct { u16 flags; u8 opaque[0xb6]; } InputRow;
extern u8 *D_00470570;
extern InputRow D_00492FCC[];
extern void reset_character_meta_control_state(void *);
extern void apply_character_animation_mode_three_adjustment(void *);
extern void FUN_001d4af0(void);
extern u32 advance_pseudorandom_state(s32);
extern void dispatch_character_operation_callback(s32, void *);
extern void dispatch_character_state_action(void *,s32);
void update_character_state_record_for_selection(void *state)
{
    u8 *actor=state;
    SlotUpdate update;
    s32 variant=-1;
    u8 *scene=D_00470570;
    s32 selected;
    s32 motion_base;
    update.mask=1u<<*(s32 *)(actor+0x1350);
    reset_character_meta_control_state(0);
    apply_character_animation_mode_three_adjustment(actor);
    selected=*(s32 *)(scene+0x8900);
    if(selected<0) {
        if((0-1)<*(s8 *)(actor+0x1ff8)) {
            u32 random;
            update.slot[*(s32 *)(actor+0x1350)]=0;
            dispatch_character_operation_callback(0,&update);
            random=advance_pseudorandom_state(0x20)/10u;
            motion_base=*(s32 *)(actor+0xba4)*2+0x2c8;
            selected = random & 1;
            *(s16 *)(actor+0x1ab8)=motion_base+selected;
        }
        return;
    }
    if(selected==*(s32 *)(actor+0x1350)) {
        u8 *partner=*(u8 **)(actor+0x1354);
        VariantRule *rule;
        s32 i;
        u8 *record;
        *(u8 *)(actor+0xcbd)=0;
        FUN_001d4af0();
        *(s16 *)(actor+0x1aba)=variant;
        *(s16 *)(actor+0x1abc)=variant;
        record=*(u8 **)(actor+0x1cf8);
        for(i=0;i<12;i++,record+=sizeof(VariantRule)) {
            rule=(VariantRule *)(record+0x94);
            if(rule->partner==-1) break;
            if(rule->partner==*(s32 *)(partner+0x1cfc) && (rule->own_mask&(1u<<*(s32 *)(actor+0xba4))) && (rule->partner_mask&(1u<<*(s32 *)(partner+0xba4)))) {
                *(s16 *)(actor+0x1aba)=rule->first;
                *(s16 *)(actor+0x1abc)=rule->second;
                variant=rule->first;
                break;
            }
        }
        if(variant<0) {
            u32 random=advance_pseudorandom_state(0x20);
            s32 selector=*(s16 *)(actor+0x13a4);
            variant=(random/10u)&1;
            if((0-1)<selector) {
                u16 flags=D_00492FCC[selector].flags;
                if(flags&0x4000) variant=1;
                else if(flags&0x1000) variant=0;
            }
            variant+=*(s32 *)(actor+0xba4)*2;
        }
        *(s32 *)(actor+0xb70)=variant+0x2a0;
        *(s16 *)(actor+0xcb6)=2;
        *(s16 *)(actor+0xcb4)=1;
        dispatch_character_state_action(actor,15);
        dispatch_character_state_action(*(u8 **)(actor+0x1354),0);
        update.slot[*(s32 *)(actor+0x1350)]=0;
        dispatch_character_operation_callback(0,&update);
    } else {
        *(u8 *)(actor+0xcbd)=0;
        FUN_001d4af0();
        *(s32 *)(actor+0xb70)=*(s32 *)(actor+0xba4)+0x2c0;
        *(s16 *)(actor+0xcb6)=2;
        *(s16 *)(actor+0xcb4)=1;
        dispatch_character_state_action(actor,15);
        dispatch_character_state_action(*(u8 **)(actor+0x1354),0);
        if(*(u32 *)(*(u8 **)(actor+0xb74)+0x10)&3) {
            *(s16 *)(actor+0xcb6)=0;
            update.slot[*(s32 *)(actor+0x1350)]=-1;
        } else {
            update.slot[*(s32 *)(actor+0x1350)]=0;
        }
        dispatch_character_operation_callback(0,&update);
    }
    *(f32 *)(actor+0x19f4)=0.5f;
    *(f32 *)(actor+0x19f8)=0.5f;
    *(f32 *)(actor+0x19fc)=0.0f;
    *(f32 *)(actor+0x1a00)=0.0f;
    *(f32 *)(actor+0x1a04)=0.0f;
    *(f32 *)(actor+0x18c0)=0.0f;
    *(f32 *)(actor+0xca4)=1.0f;
    *(f32 *)(actor+0xca8)=0.0f;
}
