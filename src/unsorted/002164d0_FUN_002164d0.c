#include "m2c_prelude.h"
#include "ordered_resource_record.h"

typedef struct EffectArgs {
    const f32 *position;
    const f32 *direction;
    u8 reserved_08[0x18];
    s16 effect_id, frame_id;
    u8 reserved_24[4];
    f32 speed;
} EffectArgs;

extern M2C_UNK *FUN_00215320(s32 selector, s64 kind);
extern void FUN_00212050(u8 *entry);
extern void FUN_00212650(void *entry);
extern void *memset_001258f8(void *destination, s32 value, u32 bytes);
extern f32 normalize_vector3_in_place(f32 direction[4]);
typedef struct Header { u8 pad[0x10]; s32 count; } Header;
typedef struct Request {
    u8 pad[0x40];
    struct Request *next;
    u8 pad44[0xC];
    Header *header;
} Request;
typedef struct State {
    u8 *resources[48];
    s32 descriptors[48];
    Request *request;
    Header *header;
} State;
extern State *D_0046FDD0;
extern u8 *D_00470570;
extern s8 D_004703F4;

void FUN_002164d0(void *packet)
{
    EffectArgs *args = packet;
    u8 *entry = (u8 *)FUN_00215320(-1, 0x10);
    s32 id = *(const volatile s16 *)&args->effect_id;
    f32 speed = *(const volatile f32 *)&args->speed;

    if (entry != 0) {
        u8 *payload;
        OrderedResourceDescriptorRoot *resource;
        *(u32 *)(entry + 8) = (u32)FUN_00212050;
        *(u32 *)(entry + 0xC) = (u32)FUN_00212650;
        payload = entry + 0x20;
        memset_001258f8(payload, 0, 0x50);
        resource = (OrderedResourceDescriptorRoot *)D_0046FDD0->resources[id];
        if (resource != 0)
            *(OrderedResourceRecord **)(entry + 0x10) = create_ordered_resource_record_with_children(
                resource, 0x04000002, 0);
        if (*(OrderedResourceRecord **)(entry + 0x10) != 0) {
            const f32 *source = args->position;
            f32 rate;
            u8 *owner;
            /* Original VU0 copy of the position. */
            asm volatile {
                lqc2 vf1, 0(source)
                sqc2 vf1, 0(payload)
            }
            {
                const f32 *direction = args->direction;
                f32 *destination = (f32 *)(payload + 0x10);
                /* Original VU0 copy of the initial direction. */
                asm volatile {
                    lqc2 vf1, 0(direction)
                    sqc2 vf1, 0(destination)
                }
            }
            normalize_vector3_in_place((f32 *)(payload + 0x10));
            owner = D_00470570;
            if (owner != 0)
                rate = *(f32 *)(owner + 0x88F0);
            else
                rate = D_004703F4 != 3 ? 1.0f : 1.2f;
            *(f32 *)(payload + 0x30) = speed * rate;
            *(u8 **)(payload + 0x20) = D_0046FDD0->resources[args->frame_id];
            *(u32 *)(payload + 0x28) =
                (u32)args->frame_id * 0x20u + 0x03001000u;
        }
    }
}
