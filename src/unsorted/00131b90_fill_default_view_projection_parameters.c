#include "m2c_prelude.h"

typedef struct { f32 x, y, z, w; } ProjectionVector;
typedef struct { f32 x, y; } ProjectionPair;
typedef struct {
    ProjectionVector vector;
    f32 viewport_width;
    f32 viewport_height;
    f32 field18;
    f32 field1C;
    f32 field20;
    f32 field24;
    f32 field28;
    f32 vertical_bias;
    f32 field30;
    f32 field34;
    f32 field38;
    f32 field3C;
    f32 field40;
    f32 field44;
    ProjectionPair near_pair;
    f32 far_scale, far_bias;
    ProjectionPair far_pair;
} ProjectionParameters;

typedef union {
    ProjectionParameters fields;
    unsigned __int128 matrix_blocks[6];
} DefaultProjectionSnapshot;

extern const DefaultProjectionSnapshot D_003F01F0[];
extern volatile f32 D_00470434, D_00470438, D_00470468;

void fill_default_view_projection_parameters(f32 *output)
{
    DefaultProjectionSnapshot defaults;
    defaults = D_003F01F0[0];
    defaults.fields.vector.x = 2047.0f / D_00470434;
    defaults.fields.vector.y = 2047.0f / D_00470438;
    defaults.fields.vector.w = D_00470468;
    defaults.fields.viewport_width = D_00470434;
    defaults.fields.viewport_height = D_00470438;
    defaults.fields.vertical_bias = D_00470468;

    {
        const ProjectionVector *v = &defaults.fields.vector;
        f32 x = v->x, y = v->y, z = v->z, w = v->w;
        output[0] = x;
        output[1] = y;
        output[2] = z;
        output[3] = w;
    }
    output[4] = defaults.fields.viewport_width;
    output[5] = defaults.fields.viewport_height;
    output[6] = defaults.fields.field18;
    output[7] = defaults.fields.field1C;
    output[8] = defaults.fields.field20;
    output[9] = defaults.fields.field24;
    output[10] = defaults.fields.field28;
    output[11] = defaults.fields.vertical_bias;
    output[12] = defaults.fields.field30;
    output[13] = defaults.fields.field34;
    output[14] = defaults.fields.field38;
    output[15] = defaults.fields.field3C;
    output[16] = defaults.fields.field40;
    output[17] = defaults.fields.field44;
    {
        const ProjectionPair *pair = &defaults.fields.near_pair;
        f32 x = pair->x, y = pair->y;
        output[18] = x;
        output[19] = y;
    }
    output[20] = defaults.fields.far_scale;
    output[21] = defaults.fields.far_bias;
    {
        const ProjectionPair *pair = &defaults.fields.far_pair;
        f32 x = pair->x, y = pair->y;
        output[22] = x;
        output[23] = y;
    }
}
