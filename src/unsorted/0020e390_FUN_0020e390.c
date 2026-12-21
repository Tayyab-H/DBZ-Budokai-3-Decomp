#include "m2c_prelude.h"

typedef union MotionVector4 {
    u128 alignment;
    f32 lane[4];
} MotionVector4;
typedef union MotionQuaternion {
    u128 alignment;
    f32 lane[4];
} MotionQuaternion;
typedef struct EffectMatrixSlot {
    u8 pad00[0x40];
    f32 matrix[16];
    u8 pad80[0x20C0];
} EffectMatrixSlot;
typedef struct ShotMatrixSlot {
    u8 pad00[0x50];
    f32 matrix[16];
    u8 pad90[0x30];
} ShotMatrixSlot;

extern EffectMatrixSlot D_00568C90[];
extern ShotMatrixSlot D_0058A090[];
extern const MotionVector4 D_0044BA40;
extern const MotionVector4 D_0044BA50;
extern void build_half_angle_quaternion(f32 *, const f32 *, const f32 *);
extern void save_vu_matrix_and_load_optional(const void *);
extern void write_motion_matrix_from_quaternion(f32 *, const MotionQuaternion *, const MotionVector4 *);

static inline void save_translation_and_restore(MotionVector4 *translation)
{
    /* VU0 macro code */
    asm volatile {
        sqc2 vf31, 0(translation)
        vmove.xyzw vf28, vf24
        vmove.xyzw vf29, vf25
        vmove.xyzw vf30, vf26
        vmove.xyzw vf31, vf27
    }
}

/* The retail callers both set flag 4 before invoking this matrix update.
 * A basis flag must select a rotation before the destination is written. */
void FUN_0020e390(s32 slot, const f32 *direction, s32 bank, u32 basis_flags)
{
    switch (bank) {
    case 0: {
        EffectMatrixSlot *entry = &D_00568C90[slot];
        MotionVector4 axis4 = D_0044BA40;
        MotionVector4 axis2 = D_0044BA50;
        MotionQuaternion rotation;
        MotionVector4 translation;
        if (basis_flags & 2)
            build_half_angle_quaternion(rotation.lane, axis2.lane, direction);
        if (basis_flags & 4)
            build_half_angle_quaternion(rotation.lane, axis4.lane, direction);
        save_vu_matrix_and_load_optional(entry->matrix);
        save_translation_and_restore(&translation);
        write_motion_matrix_from_quaternion(entry->matrix, &rotation, &translation);
        break;
    }
    case 1: {
        ShotMatrixSlot *entry = &D_0058A090[slot];
        MotionVector4 axis4 = D_0044BA40;
        MotionVector4 axis2 = D_0044BA50;
        MotionQuaternion rotation;
        MotionVector4 translation;
        if (basis_flags & 2)
            build_half_angle_quaternion(rotation.lane, axis2.lane, direction);
        if (basis_flags & 4)
            build_half_angle_quaternion(rotation.lane, axis4.lane, direction);
        save_vu_matrix_and_load_optional(entry->matrix);
        save_translation_and_restore(&translation);
        write_motion_matrix_from_quaternion(entry->matrix, &rotation, &translation);
        break;
    }
    }
}
