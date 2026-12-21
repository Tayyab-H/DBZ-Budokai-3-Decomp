#include "m2c_prelude.h"

typedef union { u128 align; f32 f[4]; } Vec;
typedef struct Character Character;
struct Character {
    u8 prefix[0x660];
    Vec marker;
    u8 pad670[0xCE0];
    s32 bank;
    Character *peer;
};

typedef struct {
    Vec origin;
    u8 pad10[0x40];
    s16 select;
    u8 pad52[8];
    s16 slot_a, slot_b;
    u8 pad5e[0xA];
    s32 descriptor;
    Character *actor;
    u32 task_flags;
    u8 pad74[0x10];
    f32 duration;
    u8 pad88[0xC];
    s16 main_kind, child_kind, aux_kind;
    u8 pad9a[6];
    s16 main_index, child_index, aux_index;
} SpawnRequest;

typedef struct {
    Vec origin, direction;
    void *resource;
    void *aux;
    s32 resource_slot;
    u8 pad2c[8];
    u32 flags;
    u8 pad38[0xC];
    s16 descriptor;
    u8 pad46[2];
    s16 slot_a, slot_b;
    u8 tail[4];
} SpawnPayload;

typedef struct Spawn {
    u8 prefix[8];
    void (*render)(u8 *);
    void (*retire)(void *);
    void *children;
    u8 pad14[4];
    f32 duration;
    u8 pad1c[4];
    SpawnPayload payload;
} Spawn;

extern u8 *D_00470570;
extern f32 D_0047040C;
extern f32 D_0047CA50[], D_0047CA7C[];
extern Vec D_00459390[];
extern Spawn *FUN_00215320(s32, s64);
extern void FUN_00211f80(u8 *);
extern void FUN_00212650(void *);
extern void *memset_001258f8(void *, s32, u32);
extern u8 *FUN_0020b020(s32, s32, s32);
extern s32 FUN_0020ad30(s32, s32, s32);
extern u8 *FUN_0020ae80(s32, s32, s32);
extern void *create_ordered_resource_record_with_children(void *, u32, s32);
extern void FUN_00209a90(u8 *, const void *);
extern void save_vu_matrix_and_load_optional(const void *);
extern f32 normalize_vector3_in_place(f32 *);

static inline void copy_vec(Vec *destination, const Vec *source)
{
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(source)
        sqc2 vf1, 0(destination)
    }
}

static inline void project_one(Vec *destination, const Vec *source)
{
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(source)
        vmulax.xyzw ACC, vf28, vf1x
        vmadday.xyzw ACC, vf29, vf1y
        vmaddaz.xyzw ACC, vf30, vf1z
        vmaddw.xyzw vf1, vf31, vf0w
        sqc2 vf1, 0(destination)
    }
}

static inline void restore_project_matrix(void)
{
    /* VU0 macro code */
    asm volatile {
        vmove.xyzw vf28, vf24
        vmove.xyzw vf29, vf25
        vmove.xyzw vf30, vf26
        vmove.xyzw vf31, vf27
    }
}

void FUN_00213f30(SpawnRequest *request)
{
    Vec direction, first_marker, second_marker, first_projected, second_projected;
    s32 actor_bank = request->actor->bank;
    Character *actor = (Character *)(D_00470570 + actor_bank * 0x2020 + 0x830);
    Spawn *spawn = FUN_00215320((s16)actor_bank, (s64)request->select);
    SpawnPayload *payload;
    s32 bank;
    s16 selection;
    u8 *root;
    u32 flags;
    s32 first_side;
    s16 aux_index;

    if (spawn == 0)
        return;

    spawn->render = FUN_00211f80;
    spawn->retire = FUN_00212650;
    payload = &spawn->payload;
    spawn->duration = request->duration;
    memset_001258f8(payload, 0, 0x50);
    selection = request->select;
    bank = request->actor->bank;
    root = FUN_0020b020(bank, request->child_kind, request->child_index);
    if (root != 0) {
        switch (selection) {
        case 1:
            if (bank != 0)
                flags = 0x04000020u;
            else
                flags = 0x04000010u;
            break;
        case 2:
            if (bank != 0)
                flags = 0x04000008u;
            else
                flags = 0x04000004u;
            break;
        case 4:
            if (bank != 0)
                flags = 0x00400020u;
            else
                flags = 0x00400010u;
            break;
        case 8: flags = 0x00400008u; break;
        case 0x10: flags = 0x04000002u; break;
        case 0x400: flags = 0x04000040u; break;
        case 0x800:
            if (bank != 0)
                flags = 0x04000100u;
            else
                flags = 0x04000080u;
            break;
        default: flags = 0; break;
        }
        spawn->children = create_ordered_resource_record_with_children(root, flags, 0);
    }

    bank = request->actor->bank;
    payload->resource = FUN_0020b020(bank, request->main_kind, request->main_index);
    payload->resource_slot = FUN_0020ad30(bank, request->main_kind, request->main_index);
    aux_index = request->aux_index;
    if (aux_index > 0)
        payload->aux = FUN_0020ae80(bank, request->aux_kind, aux_index);
    else
        payload->aux = 0;

    if (spawn->children != 0) {
        copy_vec(&payload->origin, &request->origin);
        FUN_00209a90((u8 *)spawn->children, request);
        copy_vec(&first_marker, &actor->marker);
        copy_vec(&second_marker, &actor->peer->marker);
        first_side = 1;
        copy_vec(&first_projected, &first_marker);
        copy_vec(&second_projected, &second_marker);
        save_vu_matrix_and_load_optional(D_00459390);
        project_one(&first_projected, &first_projected);
        project_one(&second_projected, &second_projected);
        restore_project_matrix();
        first_projected.f[0] = 0.5f * D_0047040C + (D_0047CA7C[0] * (first_projected.f[0] * D_0047CA50[0])) / first_projected.f[2];
        second_projected.f[0] = 0.5f * D_0047040C + (D_0047CA7C[0] * (second_projected.f[0] * D_0047CA50[0])) / second_projected.f[2];
        if (first_projected.f[0] < second_projected.f[0])
            first_side = 0;
        if (first_side != 0) {
            const Vec *base = *(Vec **)(D_00470570 + 0x264);
            const Vec *next = base + 1;
            Vec *out = &direction;
            /* VU0 macro code */
            asm {
                lqc2 vf1, 0(next)
                lqc2 vf2, 0(base)
                vsub.xyz vf1, vf1, vf2
                sqc2 vf1, 0(out)
            }
        } else {
            const Vec *base = *(Vec **)(D_00470570 + 0x264);
            const Vec *next = base + 1;
            Vec *out = &direction;
            /* VU0 macro code */
            asm {
                lqc2 vf1, 0(base)
                lqc2 vf2, 0(next)
                vsub.xyz vf1, vf1, vf2
                sqc2 vf1, 0(out)
            }
        }
        normalize_vector3_in_place(direction.f);
        copy_vec(&payload->direction, &direction);
        payload->slot_a = request->slot_a;
        payload->slot_b = request->slot_b;
        payload->flags = request->task_flags;
        payload->descriptor = (s16)request->descriptor;
    }
}
