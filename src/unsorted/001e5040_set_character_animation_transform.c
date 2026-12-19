#include "m2c_prelude.h"

extern const u8 D_003F0800[];
extern void save_vu_matrix_and_load_optional(const void *);
extern void rotate_loaded_vu_matrix_pair_about_y(s32);
extern void install_character_transform_resource_context(u8 *);
extern void apply_masked_motion_matrix_offsets(void *, u32);

void set_character_animation_transform(u8 *state)
{
    u8 *resource = *(u8 **)(state + 0xb88);
    s32 selected = *(s32 *)(resource + 0x40c);
    u8 *matrix;
    f32 *offset;
    f32 transformed[4];
    u32 flags;
    if (selected < 0)
        matrix = 0;
    else
        matrix = ((u8 **)(resource + 8))[selected];
    offset = (f32 *)((u32)matrix + 0x50u);
    save_vu_matrix_and_load_optional(D_003F0800);
    rotate_loaded_vu_matrix_pair_about_y(*(s32 *)(state + 0x17a4));
    {
        f32 *target = transformed;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(offset)
            vmulax.xyzw acc, vf28, vf1x
            vmadday.xyzw acc, vf29, vf1y
            vmaddz.xyz vf1, vf30, vf1z
            sqc2 vf1, 0(target)
            vmove.xyzw vf28, vf24
            vmove.xyzw vf29, vf25
            vmove.xyzw vf30, vf26
            vmove.xyzw vf31, vf27
        }
    }
    if (*(u32 *)(state + 0x1864) & 1) {
        *(f32 *)(state + 0x40) += transformed[0];
        *(f32 *)(state + 0x48) += transformed[2];
        offset[0] = 0.0f;
        offset[2] = 0.0f;
    }
    if (*(u32 *)(state + 0x1864) & 2) {
        *(f32 *)(state + 0x44) += transformed[1];
        offset[1] = 0.0f;
    }
    flags = *(u32 *)(state + 0x1864);
    if (flags & 4) {
        *(f32 *)(state + 0x44) += transformed[1];
        offset[1] -= transformed[1];
    } else if (flags & 8) {
        offset[1] = (*(f32 **)(state + 0xbb4))[3];
    }
    save_vu_matrix_and_load_optional(matrix);
    /* VU0 macro code */
    asm volatile {
        lqc2 vf31, 0(offset)
        sqc2 vf28, 0(matrix)
        sqc2 vf29, 0x10(matrix)
        sqc2 vf30, 0x20(matrix)
        sqc2 vf31, 0x30(matrix)
        vmove.xyzw vf28, vf24
        vmove.xyzw vf29, vf25
        vmove.xyzw vf30, vf26
        vmove.xyzw vf31, vf27
    }
    install_character_transform_resource_context(resource);
    apply_masked_motion_matrix_offsets(state + 0x650, 0xffffffffu);
    {
        u8 *target = state + 0x80;
        u8 *source = state + 0x650;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(target)
        }
    }
    *(f32 *)(state + 0x84) += **(f32 **)(state + 0xb94);
    {
        u8 *target = state + 0x60;
        u8 *source = state + 0x650;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(target)
        }
    }
    if (!*(s8 *)(state + 0x1ff9)) {
        *(f32 *)(state + 0x64) = *(f32 *)(state + 0x44);
        goto clear_flags;
    }
    *(f32 *)(state + 0x64) = *(f32 *)(state + 0x44);
clear_flags:
    *(u32 *)(state + 0x1864) = 0;
}
