#include "m2c_prelude.h"

s32 FUN_002a8f70();
void cleanup_audio_routes(s32);
void release_pool_block(void *);
typedef struct Pool {
    s32 count;
    s32 pad04;
    s32 rows;
    u8 pad0c[0x3c];
    struct Record { s32 handle; u8 rest[28]; } **entries;
    u8 pad4c[8];
    void *block;
} Pool;
extern Pool *D_004708CC;

void FUN_0029ec40(void)
{
    Pool *p;
    s32 i, j;
    s32 handle;
    p = D_004708CC;
    if (p->block != 0) {
        for (i = 0; i < p->rows; i++) {
            for (j = 0; j < p->count; j++) {
                handle = p->entries[j][i].handle;
                if (FUN_002a8f70() != 1 || handle >= 2) {
                    cleanup_audio_routes(p->entries[j][i].handle);
                }
            }
        }
        release_pool_block(p->block);
        p->block = 0;
    }
    if (p->entries != 0) {
        for (j = 0; j < p->count; j++) {
            if (p->entries[j] != 0) {
                release_pool_block(p->entries[j]);
                p->entries[j] = 0;
            }
        }
        release_pool_block(p->entries);
        p->entries = 0;
    }
}
