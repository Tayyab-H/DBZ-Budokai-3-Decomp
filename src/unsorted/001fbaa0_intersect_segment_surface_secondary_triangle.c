#include "m2c_prelude.h"
#include "vector_math.h"

typedef union {
    f32 v[4];
    u128 aligned;
} CollisionVector;

typedef struct {
    f32 normal[4];
    u32 metadata;
    u32 triangle[3];
} CollisionTriangle;

/* The plane intersection and area tests share aligned vector scratch. */
typedef struct {
    CollisionVector area, edge_a, edge_b, hit, direction;
    CollisionVector parts[3];
    CollisionVector radii[3];
    const CollisionVector *vertices[3];
} TriangleScratch;

extern s32 D_0051CD28[];

s32 intersect_segment_surface_secondary_triangle(
    f32 *out_hit, f32 *out_normal, const f32 *start, const f32 *end,
    const u8 *vertex_array, const CollisionTriangle *triangle)
{
    TriangleScratch work;
    const CollisionVector *mesh;
    const f32 *surface_normal;
    f32 length, plane, parallel, distance, whole_area, sum_area;
    s32 i;

    if (!D_0051CD28[0])
        return 0;

    mesh = (const CollisionVector *)(vertex_array + 0x10);
    surface_normal = triangle->normal;
    work.vertices[0] = &mesh[triangle->triangle[0]];
    work.vertices[1] = &mesh[triangle->triangle[1]];
    work.vertices[2] = &mesh[triangle->triangle[2]];
    plane = -(work.vertices[0]->v[0] * triangle->normal[0]
            + work.vertices[0]->v[1] * triangle->normal[1]
            + work.vertices[0]->v[2] * triangle->normal[2]);
    {
        f32 *d = work.direction.v;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(end)
            lqc2 vf2, 0(start)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(d)
        }
    }

    parallel = dot_product_xyz(work.direction.v, surface_normal);
    if (parallel < 0.001f && !(parallel <= -0.001f))
        return 0;
    length = length_xyz(work.direction.v);
    normalize_vector3_in_place(work.direction.v);
    plane = -(plane + dot_product_xyz(surface_normal, start));
    distance = plane / dot_product_xyz(surface_normal, work.direction.v);
    if (!(distance <= length) || distance < 0.0f)
        return 0;

    scale_vector4(distance, work.hit.v, work.direction.v);
    {
        f32 *d = work.hit.v;
        /* VU0 macro code */
        asm {
            lqc2 vf1, 0(d)
            lqc2 vf2, 0(start)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(d)
        }
    }
    {
        const CollisionVector *a = work.vertices[1];
        f32 *d = work.edge_a.v;
        const CollisionVector *b = work.vertices[0];
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(a)
            lqc2 vf2, 0(b)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(d)
        }
    }
    {
        const CollisionVector *a;
        const CollisionVector *b;
        f32 *d;
        d = work.edge_b.v;
        b = work.vertices[1];
        a = work.vertices[2];
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(a)
            lqc2 vf2, 0(b)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(d)
        }
    }
    {
        f32 *d;
        f32 *a;
        f32 *b;
        a = work.edge_a.v;
        d = work.area.v;
        b = work.edge_b.v;
        /* VU0 macro code */
        asm {
            lqc2 vf1, 0(a)
            lqc2 vf2, 0(b)
            vopmula.xyz ACC, vf1, vf2
            vopmsub.xyz vf1, vf2, vf1
            sqc2 vf1, 0(d)
        }
    }

    for (i = 0; i < 3; ++i) {
        f32 *d;
        const CollisionVector *a;
        f32 *b;
        a = work.vertices[i];
        d = work.radii[i].v;
        b = work.hit.v;
        /* VU0 macro code */
        asm {
            lqc2 vf1, 0(a)
            lqc2 vf2, 0(b)
            vsub.xyz vf1, vf1, vf2
            sqc2 vf1, 0(d)
        }
    }

    {
        f32 *d = work.parts[0].v;
        f32 *a = work.radii[0].v;
        f32 *b = work.radii[1].v;
        /* VU0 macro code */
        asm {
            lqc2 vf1, 0(a)
            lqc2 vf2, 0(b)
            vopmula.xyz ACC, vf1, vf2
            vopmsub.xyz vf1, vf2, vf1
            sqc2 vf1, 0(d)
        }
    }
    {
        f32 *d = work.parts[1].v;
        f32 *a = work.radii[1].v;
        f32 *b = work.radii[2].v;
        /* VU0 macro code */
        asm {
            lqc2 vf1, 0(a)
            lqc2 vf2, 0(b)
            vopmula.xyz ACC, vf1, vf2
            vopmsub.xyz vf1, vf2, vf1
            sqc2 vf1, 0(d)
        }
    }
    {
        f32 *d = work.parts[2].v;
        f32 *a = work.radii[2].v;
        f32 *b = work.radii[0].v;
        /* VU0 macro code */
        asm {
            lqc2 vf1, 0(a)
            lqc2 vf2, 0(b)
            vopmula.xyz ACC, vf1, vf2
            vopmsub.xyz vf1, vf2, vf1
            sqc2 vf1, 0(d)
        }
    }

    whole_area = length_xyz(work.area.v);
    sum_area = length_xyz(work.parts[0].v);
    sum_area += length_xyz(work.parts[1].v);
    distance = length_xyz(work.parts[2].v);
    if (distance + sum_area <= whole_area + 0.01f) {
        const f32 *normal = surface_normal;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(normal)
            sqc2 vf1, 0(out_normal)
        }
        {
            f32 *hit = work.hit.v;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(hit)
                sqc2 vf1, 0(out_hit)
            }
        }
        return 1;
    }
    return 0;
}
