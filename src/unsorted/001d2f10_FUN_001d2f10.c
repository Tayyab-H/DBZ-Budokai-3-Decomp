#include "m2c_prelude.h"
#include <stddef.h>

typedef union { u128 aligned; f32 lane[4]; } RenderPoint;
typedef struct { RenderPoint col[4]; } RenderMatrix;
typedef struct RenderSource RenderSource;
struct RenderSource {
    u8 pad00[0x10];
    RenderPoint translation;
    u8 pad20[0x18];
    const RenderSource *fallback;
};
typedef struct {
    u8 pad00[0xA0];
    RenderPoint orientation;
    u8 padB0[0x78];
    const RenderSource *source;
} RenderNode;
typedef struct {
    u8 pad00[0x18];
    u32 flags;
    u8 pad1C[0x44];
    f32 weight;
} RenderConfig;

extern RenderConfig *D_00470598;
extern RenderNode *D_0047059C;
extern RenderMatrix *D_0046FDB0;
extern void save_vu_matrix_and_load_optional(const void *);
extern void apply_quaternion_transform_to_vu_matrix(const void *, const void *);
extern void transform_vectors_with_vu_matrix(const void *);
extern void scale_vector4(f32, f32 *, const f32 *);

void FUN_001d2f10(RenderPoint *point)
{
    RenderConfig *config = D_00470598;
    RenderNode *node = D_0047059C;
    const RenderSource *source;
    const RenderMatrix *matrix;
    RenderPoint anchor, local, primary, comparison, delta;
     RenderPoint *anchor_in;
    RenderPoint *delta_out, *primary_in, *secondary_in, *delta_in;
    f32 weight = config->weight;
    source = node->source;
    matrix = D_0046FDB0;
    if (weight <= 0.0f) goto done;
    if (config->flags & 0x10) goto done;

    {
        RenderPoint *anchor_out = &anchor;
        const RenderPoint *input = &source->translation;
        /* VU0: copy the aligned primary translation. */
        asm volatile {
            lqc2 vf1, 0(input)
            sqc2 vf1, 0(anchor_out)
        }
    }
    {
        const RenderPoint *alternate = &source->fallback->translation;
        RenderPoint *local_out = &local;
        /* VU0: copy the aligned comparison translation. */
        asm volatile {
            lqc2 vf1, 0(alternate)
            sqc2 vf1, 0(local_out)
        }
    }
    save_vu_matrix_and_load_optional(matrix);
    apply_quaternion_transform_to_vu_matrix(&node->orientation, &anchor);
    {
    RenderPoint *primary_out = &primary;
    const RenderPoint *rotate_in = &local;
    /* VU0: rotate the comparison vector in the primary basis. */
    asm volatile {
        lqc2 vf1, 0(rotate_in)
        vmulax.xyzw ACC, vf28, vf1
        vmadday.xyzw ACC, vf29, vf1
        vmaddz.xyz vf1, vf30, vf1
        sqc2 vf1, 0(primary_out)
        vmove.xyzw vf28, vf24
        vmove.xyzw vf29, vf25
        vmove.xyzw vf30, vf26
        vmove.xyzw vf31, vf27
    }
    }
    save_vu_matrix_and_load_optional(matrix);
    anchor_in = &anchor;
    /* VU0: add the source translation in the saved basis. */
    asm volatile {
        lqc2 vf1, 0(anchor_in)
        vmulax.xyzw ACC, vf28, vf1
        vmadday.xyzw ACC, vf29, vf1
        vmaddaz.xyzw ACC, vf30, vf1
        vmaddw.xyzw vf31, vf31, vf0
    }
    transform_vectors_with_vu_matrix(node);
    {
    RenderPoint *comparison_out = &comparison;
    const RenderPoint *comparison_in = &local;
    /* VU0: transform the vector using the node matrix. */
    asm volatile {
        lqc2 vf1, 0(comparison_in)
        vmulax.xyzw ACC, vf28, vf1
        vmadday.xyzw ACC, vf29, vf1
        vmaddz.xyz vf1, vf30, vf1
        sqc2 vf1, 0(comparison_out)
        vmove.xyzw vf28, vf24
        vmove.xyzw vf29, vf25
        vmove.xyzw vf30, vf26
        vmove.xyzw vf31, vf27
    }
    }
    primary_in = &primary;
    secondary_in = &comparison;
    delta_out = &delta;
    /* VU0: compute the orientation difference without modifying W. */
    asm volatile {
        lqc2 vf1, 0(primary_in)
        lqc2 vf2, 0(secondary_in)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(delta_out)
    }
    scale_vector4(config->weight, delta.lane, delta.lane);
    delta_in = &delta;
    /* VU0: add the weighted difference to XYZ and preserve input W. */
    asm volatile {
        lqc2 vf1, 0(point)
        lqc2 vf2, 0(delta_in)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(point)
    }
done:
    return;
}
