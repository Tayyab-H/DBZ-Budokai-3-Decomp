#include "m2c_prelude.h"

extern u8 D_00459390[];
extern const u8 D_003F0800[];
extern void invert_affine_matrix_or_current_vu_transform(f32 matrix[16]);
extern void save_vu_matrix_and_load_optional(const void *matrix);

void FUN_0020d5c0(void *output, const void *source, const void *position, s32 mode)
{
    f32 inverse[16] __attribute__((aligned(16)));
    f32 basis[16] __attribute__((aligned(16)));

    if (source != 0) {
        f32 *copy = inverse;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(source)
            lqc2 vf2, 0x10(source)
            lqc2 vf3, 0x20(source)
            lqc2 vf4, 0x30(source)
            sqc2 vf1, 0(copy)
            sqc2 vf2, 0x10(copy)
            sqc2 vf3, 0x20(copy)
            sqc2 vf4, 0x30(copy)
        }
    } else {
        f32 *copy = inverse;
        const u8 *fallback = D_00459390;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(fallback)
            lqc2 vf2, 0x10(fallback)
            lqc2 vf3, 0x20(fallback)
            lqc2 vf4, 0x30(fallback)
            sqc2 vf1, 0(copy)
            sqc2 vf2, 0x10(copy)
            sqc2 vf3, 0x20(copy)
            sqc2 vf4, 0x30(copy)
        }
    }
    invert_affine_matrix_or_current_vu_transform(inverse);

    {
        f32 *copy = basis;
        const u8 *identity = D_003F0800;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(identity)
            lqc2 vf2, 0x10(identity)
            lqc2 vf3, 0x20(identity)
            lqc2 vf4, 0x30(identity)
            sqc2 vf1, 0(copy)
            sqc2 vf2, 0x10(copy)
            sqc2 vf3, 0x20(copy)
            sqc2 vf4, 0x30(copy)
        }
    }
    if (mode & 1) {
        f32 yy = inverse[5], yz = inverse[6], zy = inverse[9], zz = inverse[10];
        basis[5] = yy;
        basis[6] = yz;
        basis[9] = zy;
        basis[10] = zz;
    }
    if (mode & 2) {
        f32 xx = inverse[0], xz = inverse[2], zx = inverse[8], zz = inverse[10];
        basis[0] = xx;
        basis[2] = xz;
        basis[8] = zx;
        basis[10] = zz;
    }
    if (mode & 4) {
        f32 xx = inverse[0], xy = inverse[1], yx = inverse[4], yy = inverse[5];
        basis[0] = xx;
        basis[1] = xy;
        basis[4] = yx;
        basis[5] = yy;
    }

    if (output != 0) {
        f32 *from;
        save_vu_matrix_and_load_optional(output);
        from = basis;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf28, 0(from)
            lqc2 vf29, 0x10(from)
            lqc2 vf30, 0x20(from)
            lqc2 vf31, 0x30(from)
            lqc2 vf31, 0(position)
            sqc2 vf28, 0(output)
            sqc2 vf29, 0x10(output)
            sqc2 vf30, 0x20(output)
            sqc2 vf31, 0x30(output)
            vmove.xyzw vf28, vf24
            vmove.xyzw vf29, vf25
            vmove.xyzw vf30, vf26
            vmove.xyzw vf31, vf27
        }
    } else {
        f32 *from = basis;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf28, 0(from)
            lqc2 vf29, 0x10(from)
            lqc2 vf30, 0x20(from)
            lqc2 vf31, 0x30(from)
            lqc2 vf31, 0(position)
        }
    }
}
