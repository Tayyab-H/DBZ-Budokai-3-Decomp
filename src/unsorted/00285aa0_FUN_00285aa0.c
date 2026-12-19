#include "m2c_prelude.h"
#include "vu_matrix_rotation.h"
#include <stddef.h>

typedef struct RenderRecordNode RenderRecordNode;
typedef struct NodeContext NodeContext;
struct RenderRecordNode {
    NodeContext *context;
    u32 flags;
    s32 mask;
    u32 modes;
    f32 frame;
};
typedef struct { u8 pad00[0x1C]; void **tracks; } StageRenderBank;
typedef struct {
    StageRenderBank *bank;
    u8 *translation;
    u8 pad08[0xC];
    RenderRecordNode *background;
    RenderRecordNode *cursor;
    RenderRecordNode *common[3];
    RenderRecordNode *overlay;
    RenderRecordNode *decorations[5];
    u8 pad40[0x221];
    u8 entry_count;
    u8 pad262[2];
    u8 mode;
    u8 previous_mode;
    u8 pad266[0x1E];
    f32 fade;
} StageAnimationOwner;

typedef char StageOwnerABI[(offsetof(StageAnimationOwner, pad40) == 0x40 &&
                            offsetof(StageAnimationOwner, entry_count) == 0x261 &&
                            offsetof(StageAnimationOwner, fade) == 0x284) ? 1 : -1];

typedef union {
    u128 alignment;
    struct { f32 x, y, z, w; } v;
} VuVector;

extern const VuVector D_003F0800[4];
extern const VuVector D_00453500[1];
extern s32 push_vu_register_state(const void *context);
extern s32 pop_vu_register_states(u32 count);
extern void compose_vu_translation_from_three_axes(f32 x, f32 y, f32 z);
extern void FUN_0013b500(s32 flags);
extern void FUN_00285950(u8 *state, s16 mode);
extern void FUN_00285530(u8 *state, s16 mode);

void FUN_00285aa0(StageAnimationOwner *raw, s16 index)
{
    struct { VuVector defaults; VuVector offset; } frame;
    u8 *owner = (u8 *)raw;
    u8 *row = owner + (s32)index * 12 + 0x44;

    frame.defaults = D_00453500[0];
    push_vu_register_state(D_003F0800);
    compose_vu_translation_from_three_axes(0.0f, 460.0f, -4000.0f);
    FUN_0013b500(0x1600);
    {
        u32 row_phase = *(const u32 *)(row + 4);
        u32 origin_phase = *(const u32 *)(owner + 0x26c);
        rotate_loaded_vu_matrix_pair_about_y(row_phase - origin_phase);
    }
    compose_vu_translation_from_three_axes(0.0f, 0.0f, 1360.0f);
    {
        VuVector *vector = &frame.offset;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf31, 0(vector)
        }
    }

    frame.offset.v.z += 4000.0f;
    frame.offset.v.z *= 2.0f;
    frame.offset.v.z -= 4000.0f;
    {
        const VuVector *basis = D_003F0800;
        /* VU0 macro code */
        asm {
            lqc2 vf28, 0(basis)
            lqc2 vf29, 16(basis)
            lqc2 vf30, 32(basis)
            lqc2 vf31, 48(basis)
        }
    }
    {
        const VuVector *vector = &frame.offset;
        /* VU0 macro code */
        asm {
            lqc2 vf31, 0(vector)
        }
    }
    FUN_00285950(owner, *(const s16 *)(row + 8));
    frame.offset.v.z += 1.0f;
    {
        const VuVector *basis = D_003F0800;
        /* VU0 macro code */
        asm {
            lqc2 vf28, 0(basis)
            lqc2 vf29, 16(basis)
            lqc2 vf30, 32(basis)
            lqc2 vf31, 48(basis)
        }
    }
    {
        const VuVector *vector = &frame.offset;
        /* VU0 macro code */
        asm {
            lqc2 vf31, 0(vector)
        }
    }
    FUN_00285530(owner, *(const s16 *)(row + 8));
    pop_vu_register_states(1);
}
