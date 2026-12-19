#include "m2c_prelude.h"

typedef struct { f32 at_cap, at_ground; } CollisionHeightBlend;
typedef struct { f32 x, y, z; } CollisionSamplePosition;

extern u8 D_00430FC0[];
extern s32 D_0051CCE0[], D_0051CD20[];
struct CollisionHeightQueryContext;
extern f32 query_collision_height(f32, f32, struct CollisionHeightQueryContext *);

f32 FUN_001b04d0(const CollisionSamplePosition *position)
{
    const u8 *row = D_00430FC0 + (u32)*D_0051CCE0 * 16;
    const CollisionHeightBlend *blend = (const CollisionHeightBlend *)(row + (u32)*D_0051CD20 * 8);
    f32 height = position->y - query_collision_height(position->x, position->z, NULL);
    f32 at_cap, weight;
    if (height < 0.0f) {
        height = 0.0f;
    }
    if (!(height <= 125.0f)) {
        height = 125.0f;
    }
    at_cap = blend->at_cap;
    weight = (125.0f - height) / 125.0f;
    return at_cap + weight * (blend->at_ground - at_cap);
}
