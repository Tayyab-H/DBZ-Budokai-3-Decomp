#include "m2c_prelude.h"

typedef struct {
    u8 header[0x30];
    struct {
        void *resource;
        u8 unknown[4];
        void *motion;
        void *descriptor;
    } work;
} SceneEffectRecord;

extern SceneEffectRecord *D_00470740[2];
extern void release_pool_block(void *);

void FUN_00248410(void)
{
    s32 i;
    u8 *work;
    SceneEffectRecord **slot;
    slot = D_00470740;
    for (i = 0; i < 2; ++i, ++slot) {
        SceneEffectRecord *record = *slot;
        if (record != NULL) {
            work = (u8 *)record + 0x30;
            release_pool_block(*(void **)(work + 8));
            release_pool_block(*(void **)(work + 0xC));
            *slot = NULL;
        }
    }
}
