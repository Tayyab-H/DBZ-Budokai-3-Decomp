/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/battle/skill_cmd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#include "m2c_prelude.h"
typedef union { u128 align; f32 lane[4]; } Vector;
extern const Vector D_004502A0;
typedef struct { f32 unk0; s16 flags,unk6; u8 *owner,*entry; u8 pad10[0x10]; Vector position,direction; } Context;
typedef struct { u8 pad00[0x10]; Vector position; u8 pad20[0x20]; Vector quaternion;
   s16 f50,f52,f54,f56,f58; u8 pad5A[0x12]; u8 *f6C;
   u8 pad70[8]; s32 f78; u8 pad7C[4]; f32 f80; u8 pad84[0xC];
   s16 f90,pad92,f94,f96,f98,pad9A[2],f9E,fA0,fA2,fA4,padA6[2],fAA; u8 padAC[4]; } Skill;
typedef struct { u8 pad00[0x10]; u8 *owner; s16 f14,f16; u8 pad18[8]; } Sound;
extern void *memset_001258f8(void *,s32,u32);
extern f32 normalize_xyz_copy_and_return_length(f32 *,const f32 *);
extern void build_half_angle_quaternion(f32 *,const f32 *,const f32 *);
extern s32 FUN_0020f690(void);
extern void prepare_shot_resource_message(void *);
extern void dispatch_character_shot_resource_operation(s32,void *);
extern void FUN_0025bd40(u8 *);
extern void dispatch_collision_event_slot(s32,s32,void *,void *,u32);
void FUN_00251a60(Context *ob) {
    Vector basis; Vector unit; Skill e; Sound sn; u8 *entry=ob->entry; basis=D_004502A0;
    if(ob->flags&0x200) return;
    if (*(s16 *)(entry+0xE2)!=0) {
        dispatch_collision_event_slot(*(s32 *)(ob->owner+0x1350),*(s32 *)(entry+0xE4),&ob->position,&basis,0);
        if (*(s16 *)(entry+0xE2)==1) return;
    }
    if(*(s16 *)(entry+0xB6)!=0) {
        memset_001258f8(&e,0,0xB0);
        e.f50=0x400;
        e.f52=*(s16 *)(entry+0xBE);
        e.f54=0;
        {
            Vector *dst=&e.position;
            Vector *src=&ob->position;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(src)
                sqc2 vf1, 0(dst)
            }
        }
        e.f56=*(s16 *)(entry+0xC0);
        e.f58=*(s16 *)(entry+0xC2);
        if((s64)e.f56==9 || e.f58==5) {
            normalize_xyz_copy_and_return_length(unit.lane,ob->direction.lane);
            build_half_angle_quaternion(e.quaternion.lane,basis.lane,unit.lane);
        }
        e.f94=*(s16 *)(entry+0xAC);
        e.f96=*(s16 *)(entry+0xAE);
        e.f98=*(s16 *)(entry+0xB0);
        e.f9E=*(s16 *)(entry+0xB2);
        e.fA0=*(s16 *)(entry+0xB4);
        e.fA2=*(s16 *)(entry+0xB6);
        e.fA4=*(s16 *)(entry+0xB8);
        e.fAA=*(s16 *)(entry+0xBA);
        e.f6C=ob->owner;
        e.f90=(s16)FUN_0020f690();
        e.f80=*(f32 *)(entry+0xC4);
        e.f78=*(s32 *)(entry+0x2C);
        prepare_shot_resource_message(&e);
        dispatch_character_shot_resource_operation(*(s16 *)(entry+0xBE),&e);
    }
    if(*(s16 *)(entry+0xBA)!=0) {
        sn.owner=ob->owner;
        sn.f14=*(s16 *)(entry+0xB2);
        sn.f16=*(s16 *)(entry+0xBA);
        FUN_0025bd40((u8 *)&sn);
    }
}

