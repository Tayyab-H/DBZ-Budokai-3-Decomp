#include "m2c_prelude.h"

typedef struct SceneResourceSlot {
    u8 *request_or_file;
    u8 *blob;
    u8 reserved08[0xE];
    u8 variant;
    u8 reserved17[0xA9];
} SceneResourceSlot;

typedef struct SceneResourceBlob {
    u8 prefix[0x14];
    u8 *relocated_entries[19];
} SceneResourceBlob;

extern u8 *D_00470570;
extern SceneResourceSlot D_0058BBB0[];
extern void relocate_resource_blob_pointers(void *);
extern void release_file_request(u8 *, s32);

void FUN_00236500(void)
{
    s32 index = 0;
    SceneResourceSlot *slot;

    if (0 < *(s32 *)(D_00470570 + 0x88D8)) {
        slot = D_0058BBB0;
        do {
            u8 *request = slot->request_or_file;
            u8 *scene;
            slot->request_or_file = *(u8 **)(request + 0x40);
            slot->blob = *(u8 **)(*(u8 **)(request + 0x40) + 0x50);
            relocate_resource_blob_pointers(slot->blob);
            *(u8 **)(request + 0x40) = 0;
            release_file_request(request, 0);

            scene = D_00470570;
            switch (*(s16 *)(scene + 0x7E2)) {
            case 1: {
                s32 row = *(s8 *)(scene + 0x8AB5);
                const u8 *values = ((const SceneResourceBlob *)slot->blob)->relocated_entries[8 + row];
                slot->variant = *values;
                break;
            }
            case 2: {
                s32 row = *(s8 *)(scene + 0x8AB5);
                s32 selector = *(s8 *)(scene + 0x8AB6);
                const u8 *values = ((const SceneResourceBlob *)slot->blob)->relocated_entries[13 + row];
                slot->variant = values[selector];
                break;
            }
            case 6:
                slot->variant = *((const SceneResourceBlob *)slot->blob)->relocated_entries[18];
                break;
            }
            ++index;
            ++slot;
        } while (index < *(s32 *)(D_00470570 + 0x88D8));
    }
}
