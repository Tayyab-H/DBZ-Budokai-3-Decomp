#include "m2c_prelude.h"
#include <stddef.h>

typedef union {
    u128 align;
    f32 lanes[4];
} ClothNormalVector;

typedef struct {
    ClothNormalVector position;
    ClothNormalVector previous;
    ClothNormalVector normal;
    u8 pad30[0x50];
} ClothNormalVertex;

typedef struct {
    ClothNormalVertex *volatile first, *volatile second;
    u8 pad08[8];
} ClothNormalLink;

typedef struct {
    u8 pad00[0x50];
    ClothNormalLink *links;
    ClothNormalVertex *vertices;
    u8 pad58[0x12];
    s16 vertex_count;
    s16 height;
    s16 layers;
} ClothNormalGrid;

typedef char ClothNormalLayout[(sizeof(ClothNormalVertex)==0x80 &&
    sizeof(ClothNormalLink)==0x10 && offsetof(ClothNormalGrid,layers)==0x6E) ? 1 : -1];

extern ClothNormalGrid *D_0047058C;
extern f32 normalize_vector3_in_place(f32 *);

static inline void direction(ClothNormalVector *out, const ClothNormalLink *edge)
{
    const ClothNormalVertex *second, *first;
    first = edge->first;
    second = edge->second;
    /* VU0: source edge direction, preserving the retail lane selection. */
    asm volatile {
        lqc2 vf1, 0(second)
        lqc2 vf2, 0(first)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
}

static inline void face_cross(ClothNormalVector *out, const ClothNormalVector *u,
                              const ClothNormalVector *v)
{
    /* VU0: original cross product sequence. */
    asm volatile {
        lqc2 vf1, 0(u)
        lqc2 vf2, 0(v)
        vopmula.xyz ACC, vf1, vf2
        vopmsub.xyz vf1, vf2, vf1
        sqc2 vf1, 0(out)
    }
}

static inline void add_normal(ClothNormalVertex *vertex, const ClothNormalVector *face)
{
    ClothNormalVector *normal = &vertex->normal;
    /* VU0: original accumulation, leaving W unchanged. */
    asm volatile {
        lqc2 vf1, 0(normal)
        lqc2 vf2, 0(face)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(normal)
    }
}

void rebuild_character_cloth_surface_normals(void)
{
    ClothNormalVector cross, u, v;
    ClothNormalGrid *grid = D_0047058C;
    ClothNormalVertex *vertex = grid->vertices;
    s32 remaining = grid->vertex_count;
    ClothNormalLink *links;
    ClothNormalLink *middle, *last;
    s32 row, layer;

    do {
        ClothNormalVector *normal = &vertex->normal;
        /* VU0: initialize native XYZ zero and W one. */
        asm volatile {
            sqc2 vf0, 0(normal)
        }
        --remaining;
        ++vertex;
    } while (remaining != 0);

    links = grid->links;
    for (layer = 0; layer < grid->layers - 1; ++layer) {
        for (row = 0; row < grid->height - 1; ++row) {
            middle = links + 1;
            last = middle + 1;

            direction(&u, links);
            direction(&v, middle);
            face_cross(&cross, &u, &v);
            add_normal(links->first, &cross);
            add_normal(links->second, &cross);
            add_normal(middle->first, &cross);
            add_normal(middle->second, &cross);

            direction(&u, last);
            face_cross(&cross, &v, &u);
            add_normal(middle->first, &cross);
            add_normal(middle->second, &cross);
            add_normal(last->first, &cross);
            add_normal(last->second, &cross);
            links += 4;
        }
        ++links;
    }

    vertex = grid->vertices;
    remaining = grid->vertex_count;
    do {
        normalize_vector3_in_place(vertex->normal.lanes);
        --remaining;
        ++vertex;
    } while (remaining != 0);
}
