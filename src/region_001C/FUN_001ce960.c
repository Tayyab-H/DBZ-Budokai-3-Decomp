#include "m2c_prelude.h"

extern f32 query_collision_height(f32, f32, void *);
extern void save_vu_matrix_and_load_optional(void *);
extern void rotate_loaded_vu_matrix_pair_about_y(s32);
extern void FUN_0013b500(s32);
extern void set_character_animation_transform(u8 *);
extern void FUN_001dcc80(u8 *);
extern void dispatch_character_state_action(void *, s32);
extern u8 D_003F0800[];
extern u8 *D_00470570;
extern u8 D_004B4220[];
extern s32 D_004B4230[];
extern f32 D_004B4234[];
extern f32 D_004B4238[];
extern f32 D_004B423C[];

static inline void copy_vec(u8 *to, u8 *from)
{
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(from)
        sqc2 vf1, 0(to)
    }
}

static inline void add_vec(u8 *sum, u8 *addend)
{
    u8 *a = sum;
    u8 *b = addend;
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(a)
    }
}

static inline void transform_vec(u8 *to, u8 *from)
{
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(from)
        vmulax.xyzw acc, vf28, vf1x
        vmadday.xyzw acc, vf29, vf1y
        vmaddz.xyz vf1, vf30, vf1z
        sqc2 vf1, 0(to)
        vmove.xyzw vf28, vf24
        vmove.xyzw vf29, vf25
        vmove.xyzw vf30, vf26
        vmove.xyzw vf31, vf27
    }
}

/* Script command: set a character's motion mode, blend weights and optional placement. */
s32 FUN_001ce960(void *vm, u8 *command)
{
    s32 *args;
    s32 value;
    u32 flags;
    u8 *motion;
    s32 kind;
    u8 *character;

    args = *(s32 **)(command + 0x2C);
    value = args[0];
    flags = args[1];
    character = ((u8 **)(D_00470570 + 0x8934))[args[2]];
    motion = character + 0x650;

    if (flags & 0x40)
        motion += 0x680;
    *(s32 *)(character + 0x1864) = 0;
    if (flags & 2)
        *(s32 *)(character + 0x1864) |= 1;
    if (flags & 4)
        *(s32 *)(character + 0x1864) |= 2;
    if (*(s32 *)(character + 0x1864) != 0)
        set_character_animation_transform(character);
    if (flags & 1) {
        *(f32 *)(motion + 0x654) = 0.01f;
        *(f32 *)(motion + 0x658) = 0.1f;
    } else {
        *(f32 *)(motion + 0x654) = 1.0f;
        *(f32 *)(motion + 0x658) = 0.0f;
        if (!(flags & 0x40))
            FUN_001dcc80(character);
    }
    *(s16 *)(motion + 0x666) = (flags & 8) ? 1 : 0;
    if (!(flags & 0x40)) {
        kind = 1;
        if (flags & 0x10) {
            *(f32 *)(character + 0xD0) = 0.0f;
            *(f32 *)(character + 0xD4) = 0.0f;
            *(f32 *)(character + 0xD8) = D_004B4238[0];
            *(f32 *)(character + 0xDC) = 1.0f;
            kind = 2;
            save_vu_matrix_and_load_optional(D_003F0800);
            rotate_loaded_vu_matrix_pair_about_y(*(s32 *)(*(u8 **)(character + 0x1354) + 0x17A4));
            {
                u8 *offset = character + 0xD0;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(offset)
                    vmulax.xyzw acc, vf28, vf1x
                    vmadday.xyzw acc, vf29, vf1y
                    vmaddz.xyz vf1, vf30, vf1z
                    sqc2 vf1, 0(offset)
                    vmove.xyzw vf28, vf24
                    vmove.xyzw vf29, vf25
                    vmove.xyzw vf30, vf26
                    vmove.xyzw vf31, vf27
                }
            }
        }
        if (flags & 0x20) {
            kind = 3;
            copy_vec(character + 0xF0, character + 0x40);
            copy_vec(character + 0x100, D_004B4220);
            switch (D_004B4230[0] & 0xF0000) {
            case 0:
                if (!(flags & 0x1000000))
                    *(f32 *)(character + 0x104) += query_collision_height(*(f32 *)(character + 0x100), *(f32 *)(character + 0x108), 0);
                break;
            case 0x10000:
                add_vec(character + 0x100, D_00470570 + 0x8960);
                break;
            case 0x20000:
                save_vu_matrix_and_load_optional(D_003F0800);
                rotate_loaded_vu_matrix_pair_about_y(*(s32 *)(character + 0x17A4));
                FUN_0013b500(*(s32 *)(character + 0x17A8));
                transform_vec(character + 0x100, character + 0x100);
                add_vec(character + 0x100, character + 0x40);
                break;
            case 0x30000:
                save_vu_matrix_and_load_optional(D_003F0800);
                rotate_loaded_vu_matrix_pair_about_y(*(s32 *)(character + 0x17A4));
                FUN_0013b500(*(s32 *)(character + 0x17A8));
                transform_vec(character + 0x100, character + 0x100);
                add_vec(character + 0x100, *(u8 **)(character + 0x1354) + 0x40);
                break;
            }
            *(f32 *)(character + 0x182C) = D_004B4234[0];
        }
    }
    *(s32 *)(motion + 0x520) = value;
    if (flags & 0x80000000)
        *(s32 *)(motion + 0x520) |= 0x10000;
    *(s16 *)(motion + 0x664) = kind;
    dispatch_character_state_action(character, (flags & 0x40) ? 0x2D : 0xF);
    if (flags & 0x80)
        *(f32 *)(motion + 0x608) = D_004B423C[0];
    return 1;
}
