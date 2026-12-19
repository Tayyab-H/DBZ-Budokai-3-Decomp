#include "m2c_prelude.h"
#include "ordered_resource_record.h"
#include <stddef.h>
typedef struct {
    const void *position;
    u8 reserve[0x1c];
    s16 index;
    s16 table_slot;
} SceneSpawnArg;
typedef struct {
    u8 reserve[8];
    void (*render)(u8 *);
    void (*retire)(void *);
    OrderedResourceRecord *record;
    u8 reserve14[0xc];
    union { u128 aligned; f32 f[4]; } positions;
    u8 reserve30[0x10];
    OrderedResourceDescriptorRoot *resource;
    s32 reserve44;
    u32 bank;
    u8 reserve4c[0x24];
} SceneSpawn;
typedef char SpawnLayout[(offsetof(SceneSpawn, positions) == 0x20 && offsetof(SceneSpawn, bank) == 0x48 && sizeof(SceneSpawn) == 0x70 && offsetof(SceneSpawnArg, table_slot) == 0x22) ? 1 : -1];
SceneSpawn *FUN_00215320(s32,s32);
void memset_001258f8(void *,s32,s32);
extern OrderedResourceDescriptorRoot **D_0046FDD0;
void FUN_00212480(u8 *);
void FUN_00212650(void *);

void FUN_00216770(SceneSpawnArg *arg)
{
    SceneSpawn *node = FUN_00215320(-1, 0x10);
    s32 index = arg->index;
    if (node)
    {
        void *dest;
        OrderedResourceDescriptorRoot *resource;
        node->render = FUN_00212480;
        node->retire = FUN_00212650;
        dest = &node->positions;
        memset_001258f8(dest, 0, 0x50);
        resource = D_0046FDD0[index];
        if (resource)
            node->record = create_ordered_resource_record_with_children(resource, 0x04000002, 0);
        if (node->record)
        {
            const void *src = arg->position;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(src)
                sqc2 vf1, 0(dest)
            }
            *(OrderedResourceDescriptorRoot **)((u8 *)dest + 0x20) = D_0046FDD0[(s32)arg->table_slot];
            *(u32 *)((u8 *)dest + 0x28) = 0x03001000u + (u32)(s32)arg->table_slot * 32u;
        }
    }
}
