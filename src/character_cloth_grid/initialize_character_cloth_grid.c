#include "m2c_prelude.h"
#include <stddef.h>

typedef union { u128 align; f32 lane[4]; } ClothGridVector;

typedef struct ClothGridVertex {
    ClothGridVector position, previous, normal, velocity, force;
    f32 x, y, z, w;
    u8 pad60[0x14];
    s32 link_count;
    f32 inverse_link_count;
    u32 reserved;
} ClothGridVertex;

typedef struct {
    ClothGridVertex *first, *second;
    f32 rest_length;
    u32 reserved;
} ClothGridLink;

typedef struct ClothGrid {
    ClothGridVector vectors[4];
    u8 params[0x10];
    ClothGridLink *links;
    ClothGridVertex *vertices;
    s32 size, link_count;
    u8 settings[0xA];
    s16 vertex_count, height, layers;
    f32 step, floor_height;
    s32 extra_width;
    void *sample_tail;
} ClothGrid;

typedef char ClothGridLayout[
    (sizeof(ClothGrid) == 0x80 && sizeof(ClothGridVertex) == 0x80 &&
     sizeof(ClothGridLink) == 0x10 && offsetof(ClothGrid, links) == 0x50 &&
     offsetof(ClothGrid, height) == 0x6C &&
     offsetof(ClothGridVertex, link_count) == 0x74) ? 1 : -1];

extern u8 *allocate_pool_block(s32, u32, const char *, s32);
extern void *memset_001258f8(void *, s32, u32);
extern const char D_00469348[];

#define CLOTH_GRID_VERTEX(g,l,r) \
    (&(g)->vertices[(u32)(r) + (u32)(g)->height * (u32)(l)])

ClothGrid *initialize_character_cloth_grid(s32 height, s32 layers, s32 extra_width, ClothGrid *grid)
{
    u32 h = (u32)height, d = (u32)layers;
    u32 vertices = (u32)height * (u32)layers;
    u32 before_end_row = h - 1U;
    u32 along_layers = before_end_row * d;
    u32 before_end_layer = d - 1U;
    u32 along_height = before_end_layer * h;
    u32 links = (along_layers + along_height) + ((before_end_row * before_end_layer) << 1);
    s16 link_count = (s16)links;
    s16 vertex_count = (s16)vertices;
    s16 allocation_size = (s16)(((u32)extra_width << 6) + (((links << 4) + 0x80U) + (vertices << 7)));
    ClothGridLink *link;
    ClothGridVertex *vertex;
    s32 layer;
    f32 x, y, dx, dy, z, w;
    s32 row, idx;

    if (grid == 0)
        grid = (ClothGrid *)allocate_pool_block((s32)allocation_size, 1, D_00469348, 0xA1);
    memset_001258f8(grid, 0, (u32)(s32)allocation_size);
    grid->links = (ClothGridLink *)((u8 *)grid + 0x80);
    grid->vertices = (ClothGridVertex *)((u32)grid->links + ((u32)(s32)link_count << 4));
    grid->sample_tail = (void *)((u32)grid->vertices + ((u32)(s32)vertex_count << 7));
    grid->size = (s32)allocation_size;
    grid->vertex_count = vertex_count;
    grid->height = (s16)height;
    grid->layers = (s16)layers;
    grid->link_count = (s32)link_count;
    grid->extra_width = extra_width;
    grid->step = 1.0f;
    {
        ClothGridVector *slot;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf0, 0(grid)
        }
        slot = &grid->vectors[1];
        /* VU0 macro code */
        asm volatile {
            sqc2 vf0, 0(slot)
        }
        slot = &grid->vectors[2];
        /* VU0 macro code */
        asm volatile {
            sqc2 vf0, 0(slot)
        }
        slot = &grid->vectors[3];
        /* VU0 macro code */
        asm volatile {
            sqc2 vf0, 0(slot)
        }
    }

    layer = 0;
    link = grid->links;
    vertex = grid->vertices;
    x = 0.0f;
    y = 0.0f;
    dx = 1.0f / (f32)(s32)(h - 1U);
    dy = 1.0f / (f32)(s32)(d - 1U);
    z = 1.0f;
    w = 1.0f;
    goto layer_test;
layer_body:
    row = 0;
    x = 0.0f;
    goto row_test;
row_body:
    {
        ClothGridVector *slot;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf0, 0(vertex)
        }
        slot = &vertex->previous;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf0, 0(slot)
        }
        slot = &vertex->velocity;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf0, 0(slot)
        }
        slot = &vertex->force;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf0, 0(slot)
        }
    }
    vertex->x = x;
    vertex->y = y;
    vertex->z = z;
    vertex->w = w;
    x += dx;
    ++vertex;

    if (layer < (s32)(d - 1U)) {
        link->first = CLOTH_GRID_VERTEX(grid, layer, row);
        ++link->first->link_count;
        link->second = CLOTH_GRID_VERTEX(grid, layer + 1, row);
        ++link->second->link_count;
        ++link;
        if (row < (s32)(h - 1U)) {
            link->first = CLOTH_GRID_VERTEX(grid, layer, row);
            ++link->first->link_count;
            link->second = CLOTH_GRID_VERTEX(grid, layer + 1, row + 1);
            ++link->second->link_count;
            ++link;
        }
    }
    if (row < (s32)(h - 1U)) {
        link->first = CLOTH_GRID_VERTEX(grid, layer, row);
        ++link->first->link_count;
        link->second = CLOTH_GRID_VERTEX(grid, layer, row + 1);
        ++link->second->link_count;
        ++link;
        if (layer < (s32)(d - 1U)) {
            link->first = CLOTH_GRID_VERTEX(grid, layer, row + 1);
            ++link->first->link_count;
            link->second = CLOTH_GRID_VERTEX(grid, layer + 1, row);
            ++link->second->link_count;
            ++link;
        }
    }
    ++row;
row_test:
    if (row < height)
        goto row_body;
    y += dy;
    ++layer;
layer_test:
    if (layer < layers)
        goto layer_body;

    vertex = grid->vertices;
    idx = 0;
    goto inverse_test;
inverse_body:
    {
        ClothGridVertex *current = (ClothGridVertex *)(((u32)idx << 7) + (u32)vertex);
        ++idx;
        current->inverse_link_count = 1.0f / (f32)current->link_count;
    }
inverse_test:
    if (idx < grid->vertex_count)
        goto inverse_body;
    return grid;
}