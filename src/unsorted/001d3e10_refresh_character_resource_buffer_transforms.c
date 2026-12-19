#include "m2c_prelude.h"
#include <stddef.h>

typedef union { u128 aligned; f32 value[4]; } PartVector;
typedef struct { PartVector column[4]; } PartMatrix;
typedef struct {
    PartVector orientation;
    u8 data10[0x38];
    s16 matrix_index;
    u8 data4a[6];
} PartFactoryEntry;
typedef struct {
    u8 data00[8];
    PartMatrix *instance_matrix[256];
    PartMatrix *working_matrices;
} PartMotion;
typedef struct {
    u8 data00[0x18];
    u32 flags;
    u8 data1c[0x154];
    PartVector local_offset;
} PartSource;
typedef struct PartSlot PartSlot;
struct PartSlot {
    PartMatrix matrix;
    PartVector translation, initial_translation, offset0, offset1, offset2;
    PartVector angles, orientation, previous_angles, previous_orientation;
    PartVector adjustment, initial_adjustment, delta0, delta1, delta2;
    PartSlot *previous, *next;
    PartFactoryEntry *factory;
    u8 data12c[4];
};
typedef struct {
    PartMotion *motion;
    PartSlot *slot;
    s32 slot_count;
    const PartSource *source;
} PartRecord;

typedef char PartLayout[(sizeof(PartSlot)==0x130 &&
    sizeof(PartFactoryEntry)==0x50 &&
    offsetof(PartFactoryEntry, matrix_index)==0x48 &&
    offsetof(PartSlot, factory)==0x128 &&
    offsetof(PartMotion, working_matrices)==0x408 &&
    offsetof(PartSource, local_offset)==0x170) ? 1 : -1];

extern void push_vu_register_state(const void *);
extern void transform_vectors_with_vu_matrix(const PartMatrix *);
extern void motion_quaternion_to_euler_angles(f32 *, f32 *, f32 *, const f32 *);
extern void copy_vu_matrix_stack_top_or_load(const void *);
extern void pop_vu_register_states(u32);

static inline void capture_translation(PartVector *out)
{
    /* VU0: capture the current translation register. */
    asm volatile {
        sqc2 vf31, 0(out)
    }
}

static inline void copy_vu_vector(PartVector *out, const PartVector *in)
{
    /* VU0: full-lane copy of one aligned vector. */
    asm volatile {
        lqc2 vf1, 0(in)
        sqc2 vf1, 0(out)
    }
}

static inline void init_vu_vector(PartVector *out)
{
    /* VU0: zero XYZ and one W using the original constant register. */
    asm volatile {
        sqc2 vf0, 0(out)
    }
}

void refresh_character_resource_buffer_transforms(PartRecord *record)
{
    PartSlot *slot;
    const PartSource *source;
    PartMotion *motion;

    if (record == NULL || record->motion == NULL) {
        return;
    }
    push_vu_register_state(NULL);
    slot = record->slot;
    source = record->source;
    motion = record->motion;

    do {
        PartFactoryEntry *factory = slot->factory;
        const PartMatrix *matrix;

        transform_vectors_with_vu_matrix(&motion->working_matrices[factory->matrix_index]);
        capture_translation(&slot->initial_translation);
        copy_vu_vector(&slot->translation, &slot->initial_translation);
        init_vu_vector(&slot->offset0);
        init_vu_vector(&slot->offset1);
        init_vu_vector(&slot->offset2);
        if (source->flags & 0x10) {
            const PartVector *in = &source->local_offset;
            /* VU0: rotate the local offset without adding the translation. */
            asm volatile {
                lqc2 vf1, 0(in)
                vmulax.xyzw ACC, vf28, vf1
                vmadday.xyzw ACC, vf29, vf1
                vmaddaz.xyzw ACC, vf30, vf1
                vmaddw.xyzw vf31, vf31, vf0
            }
            capture_translation(&slot->initial_adjustment);
            copy_vu_vector(&slot->adjustment, &slot->initial_adjustment);
            init_vu_vector(&slot->delta0);
            init_vu_vector(&slot->delta1);
            init_vu_vector(&slot->delta2);
        }

        matrix = motion->instance_matrix[factory->matrix_index];
        /* VU0: preserve the stock four-register load/store matrix transfer. */
        asm volatile {
            lqc2 vf1, 0(matrix)
            lqc2 vf2, 0x10(matrix)
            lqc2 vf3, 0x20(matrix)
            lqc2 vf4, 0x30(matrix)
            sqc2 vf1, 0(slot)
            sqc2 vf2, 0x10(slot)
            sqc2 vf3, 0x20(slot)
            sqc2 vf4, 0x30(slot)
        }
        copy_vu_vector(&slot->orientation, &factory->orientation);
        motion_quaternion_to_euler_angles(&slot->angles.value[0], &slot->angles.value[1],
                                          &slot->angles.value[2], slot->orientation.value);
        copy_vu_vector(&slot->previous_orientation, &slot->orientation);
        copy_vu_vector(&slot->previous_angles, &slot->angles);
        copy_vu_matrix_stack_top_or_load(NULL);
        slot = slot->next;
    } while (slot != NULL);

    pop_vu_register_states(1);
}
