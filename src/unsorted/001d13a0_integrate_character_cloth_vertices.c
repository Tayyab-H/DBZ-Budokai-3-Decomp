#include "m2c_prelude.h"
#include <stddef.h>

typedef union {
    u128 alignment;
    f32 lane[4];
} ClothWorkVector;

typedef struct {
    ClothWorkVector position;
    u8 pad10[0x20];
    ClothWorkVector velocity;
    ClothWorkVector force;
    u8 pad50[0x14];
    f32 drag;
    u8 pad68[8];
    u32 flags;
    u8 pad74[0xC];
} ClothIntegrationVertex;

typedef struct {
    u8 pad00[0x54];
    ClothIntegrationVertex *vertices;
    u8 pad58[0x12];
    s16 vertex_count;
    u8 pad6C[4];
    f32 step;
    f32 floor;
} ClothIntegrationGrid;

extern ClothIntegrationGrid *D_0047058C;
extern u32 get_render_feature_flags(void);
extern void scale_vector4(f32, f32 *, const f32 *);

typedef char ClothIntegrationLayout[(sizeof(ClothIntegrationVertex)==0x80 &&
    offsetof(ClothIntegrationVertex,flags)==0x70 &&
    offsetof(ClothIntegrationGrid,step)==0x70) ? 1 : -1];

void integrate_character_cloth_vertices(void)
{
    ClothWorkVector work;
    ClothIntegrationGrid *grid = D_0047058C;
    ClothIntegrationVertex *v;
    s32 count, clamp_floor;
    f32 step, floor;

    if (get_render_feature_flags() & 4u)
        clamp_floor = 0;
    else
        clamp_floor = 1;

    v = grid->vertices;
    count = grid->vertex_count;
    step = grid->step;
    floor = grid->floor;

    do {
        if (!(v->flags & 1u)) {
            ClothWorkVector *velocity, *scaled;
            f32 *out = work.lane;
            const f32 *force = v->force.lane;
            scale_vector4(step, out, force);
            velocity = &v->velocity;
            scaled = &work;
            /* VU0: preserve the original aligned velocity accumulation. */
            asm volatile {
                lqc2 vf1, 0(velocity)
                lqc2 vf2, 0(scaled)
                vadd.xyz vf1, vf1, vf2
                sqc2 vf1, 0(velocity)
            }
            scale_vector4(v->drag, v->velocity.lane, v->velocity.lane);
            {
                ClothWorkVector *motion = &v->velocity;
                /* VU0: add velocity to position, leaving W unchanged. */
                asm volatile {
                    lqc2 vf1, 0(v)
                    lqc2 vf2, 0(motion)
                    vadd.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(v)
                }
            }
            {
                ClothWorkVector *force = &v->force;
                /* VU0: restore the retail baseline (zero XYZ, W = 1). */
                asm volatile {
                    sqc2 vf0, 0(force)
                }
            }
            if (clamp_floor && v->position.lane[1] < floor)
                v->position.lane[1] = floor;
        }
        --count;
        ++v;
    } while (count != 0);
}
