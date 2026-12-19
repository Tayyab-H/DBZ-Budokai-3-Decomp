#include "m2c_prelude.h"
#include <stddef.h>

typedef union { u128 aligned; f32 lane[4]; } SolverVector;
typedef struct {
    SolverVector position;
    u8 data10[0x50];
    f32 unknown_weight, layer_parameter, damping, rest_distance;
    u8 data70[0x10];
} SolverVertex;
typedef struct {
    SolverVertex *first, *second;
    f32 rest_length;
    u8 data0c[4];
} SolverLink;
typedef struct {
    u8 data00[0x48];
    f32 layer_start, layer_end;
    SolverLink *links;
    SolverVertex *vertices;
    u8 data58[4];
    s32 link_count;
    u8 data60[0x0C];
    s16 height, layers;
} SolverGrid;

typedef char SolverLayout[(sizeof(SolverVertex)==0x80 && sizeof(SolverLink)==0x10 &&
    offsetof(SolverGrid,height)==0x6C && offsetof(SolverGrid,links)==0x50) ? 1 : -1];

extern f32 distance_between_xyz_points(const f32 *, const f32 *);
extern f32 sinf_0011f4c0(f32);

void initialize_character_cloth_solver_state(SolverGrid *grid)
{
    SolverLink *link;
    s32 remaining;
    s32 height, layers, layer, row;
    f32 parameter, step;

    if (grid == NULL) {
        return;
    }
    /* Retail repeats the first link in both passes; its cursor does not advance. */
    link = grid->links;
    remaining = grid->link_count;
    do {
        f32 length = distance_between_xyz_points(link->first->position.lane,
                                                 link->second->position.lane);
        --remaining;
        link->rest_length = length;
    } while (remaining != 0);

    link = grid->links;
    remaining = grid->link_count;
    do {
        SolverVertex *first = link->first;
        --remaining;
        first->unknown_weight = 10000.0f;
        link->second->unknown_weight = 10000.0f;
    } while (remaining != 0);

    layers = grid->layers;
    parameter = grid->layer_start;
    step = grid->layer_end;
    height = grid->height;
    step = (step - parameter) / (f32)layers;
    for (layer = 1; layer < layers; ++layer) {
        f32 damping = 0.3f + 0.7f * sinf_0011f4c0(3.1415927f * ((f32)layer / (f32)layers));
        for (row = 0; row < height; ++row) {
            SolverVertex *vertex = &grid->vertices[row + grid->height * layer];
            vertex->layer_parameter = parameter;
            vertex->damping = damping;
        }
        parameter += step;
    }

    {
        s32 rest_row, rest_layer, row_offset;
        SolverVertex *previous;
        rest_row = 0;
        if (rest_row < height) {
            row_offset = 0;
            do {
                previous = (SolverVertex *)((u8 *)grid->vertices + row_offset);
                previous->rest_distance = 0.0f;
                rest_layer = 1;
                if (rest_layer < layers) do {
                    const SolverVertex *from = previous;
                    f32 distance;
                    previous = &grid->vertices[rest_row + grid->height * rest_layer];
                    distance = distance_between_xyz_points(previous->position.lane, from->position.lane);
                    ++rest_layer;
                    previous->rest_distance = distance;
                } while (rest_layer < layers);
                ++rest_row;
                row_offset += sizeof(SolverVertex);
            } while (rest_row < height);
        }
    }
}
