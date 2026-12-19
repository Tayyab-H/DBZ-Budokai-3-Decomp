#include "m2c_prelude.h"
#include <stddef.h>

typedef union { u128 aligned; f32 lane[4]; } ChainVector;
typedef struct {
    ChainVector basis[3];
    ChainVector translation;
} ChainMatrix;
typedef struct {
    ChainMatrix matrix;
    ChainVector orientation;
} ChainTransform;
typedef struct ChainEntry ChainEntry;
struct ChainEntry {
    u8 pad00[0x40];
    ChainEntry *next;
    u8 pad44[4];
    s16 index;
    u8 pad4A[6];
};
typedef struct {
    u8 pad00[0x14];
    ChainEntry *entries;
} ChainFactory;
typedef struct {
    u8 pad00[4];
    ChainFactory *factory;
    ChainTransform *records[256];
    u32 matrix_address;
} ChainMotion;

typedef char ChainLayout[(sizeof(ChainEntry) == 0x50 &&
    sizeof(ChainMatrix) == 0x40 && offsetof(ChainMotion, matrix_address) == 0x408 &&
    offsetof(ChainTransform, orientation) == 0x40) ? 1 : -1];

extern f32 normalize_vector3_in_place(f32 *);
extern void save_vu_matrix_and_load_optional(const void *);
extern void invert_affine_matrix_or_current_vu_transform(const void *);
extern void build_half_angle_quaternion(f32 *, const f32 *, const f32 *);
extern void multiply_quaternion_xyzw(f32 *, const f32 *, const f32 *);
extern void apply_quaternion_transform_to_vu_matrix(const void *, const void *);
extern void rebuild_motion_chain_matrices(ChainEntry *);
extern void push_vu_register_state(const void *);
extern void pop_vu_register_states(u32);
extern ChainTransform **D_004705C0;
extern const ChainMatrix *D_004705D0;

void apply_motion_chain_point_rotation(ChainMotion *motion, s32 root_index, const ChainVector *point)
{
    ChainVector to_root, to_point, node_position, root_position, delta;
    ChainEntry *node;
    ChainTransform *record;
    s32 node_index;
    s32 next_index;
    {
    const ChainFactory *factory = motion->factory;
    ChainVector *destination = &node_position;
    u32 root_offset = (u32)root_index * sizeof(ChainEntry);
    const ChainVector *source;
    node = ((ChainEntry *)((u8 *)factory->entries + root_offset))->next->next;
    source = (const ChainVector *)(motion->matrix_address + (u32)node->index * 0x40u + 0x30);
    /* VU0: take an aligned snapshot of the current node's translation. */
    asm volatile {
        lqc2 vf1, 0(source)
        sqc2 vf1, 0(destination)
    }
    }
    {
        const ChainVector *root_translation;
        ChainVector *root_snapshot = &root_position;
        root_translation = (const ChainVector *)(motion->matrix_address + (u32)root_index * 0x40u + 0x30);
        /* VU0: take the original aligned root translation. */
        asm volatile {
            lqc2 vf1, 0(root_translation)
            sqc2 vf1, 0(root_snapshot)
        }
    }
    {
        ChainVector *direction = &to_root;
        ChainVector *root = &root_position;
        ChainVector *origin = &node_position;
        /* VU0: compute the XYZ direction from the node to the root. */
        asm volatile {
            lqc2 vf1, 0(root)
            lqc2 vf2, 0(origin)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(direction)
        }
    }
    normalize_vector3_in_place(to_root.lane);
    {
        ChainVector *direction = &to_point;
        ChainVector *origin = &node_position;
        /* VU0: compute the XYZ direction from the node to the supplied point. */
        asm volatile {
            lqc2 vf1, 0(point)
            lqc2 vf2, 0(origin)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(direction)
        }
    }
    normalize_vector3_in_place(to_point.lane);
    save_vu_matrix_and_load_optional((const void *)(motion->matrix_address + (u32)node->index * 0x40u));
    invert_affine_matrix_or_current_vu_transform(NULL);
    {
        ChainVector *out = &to_root;
        const ChainVector *in = &to_root;
        /* VU0: rotate the root direction in the original inverse basis. */
        asm volatile {
            lqc2 vf1, 0(in)
            vmulax.xyzw ACC, vf28, vf1
            vmadday.xyzw ACC, vf29, vf1
            vmaddz.xyz vf1, vf30, vf1
            sqc2 vf1, 0(out)
        }
    }
    {
        ChainVector *out = &to_point;
        const ChainVector *in = &to_point;
        /* VU0: rotate the target direction and restore the saved basis. */
        asm volatile {
            lqc2 vf1, 0(in)
            vmulax.xyzw ACC, vf28, vf1
            vmadday.xyzw ACC, vf29, vf1
            vmaddz.xyz vf1, vf30, vf1
            sqc2 vf1, 0(out)
            vmove.xyzw vf28, vf24
            vmove.xyzw vf29, vf25
            vmove.xyzw vf30, vf26
            vmove.xyzw vf31, vf27
        }
    }
    build_half_angle_quaternion(delta.lane, to_root.lane, to_point.lane);
    record = motion->records[node->index];
    multiply_quaternion_xyzw(record->orientation.lane, record->orientation.lane, delta.lane);
    save_vu_matrix_and_load_optional(record);
    apply_quaternion_transform_to_vu_matrix(&delta, NULL);
    /* VU0: publish the rotated basis and restore the previous registers. */
    asm volatile {
        sqc2 vf28, 0(record)
        sqc2 vf29, 0x10(record)
        sqc2 vf30, 0x20(record)
        sqc2 vf31, 0x30(record)
        vmove.xyzw vf28, vf24
        vmove.xyzw vf29, vf25
        vmove.xyzw vf30, vf26
        vmove.xyzw vf31, vf27
    }
    node_index = node->index;
    D_004705C0 = &motion->records[node_index];
    D_004705D0 = (const ChainMatrix *)(motion->matrix_address + (u32)node_index * 0x40u);
    next_index = motion->factory->entries[node_index].next->index;
    push_vu_register_state((const void *)(motion->matrix_address + (u32)next_index * 0x40u));
    rebuild_motion_chain_matrices(&motion->factory->entries[node_index]);
    pop_vu_register_states(1);
}
