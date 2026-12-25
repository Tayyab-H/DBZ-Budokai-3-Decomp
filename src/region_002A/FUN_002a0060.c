#include "m2c_prelude.h"
typedef struct AudioRecord {
    s32 handle;
    u8 reserved[28];
} AudioRecord;
typedef struct AudioPool {
    s32 column_count;
    s32 unused_04;
    s32 row_count;
    u8 reserved_0c[0x3c];
    AudioRecord **entries;
    u8 reserved_4c[8];
    s32 *row_handles;
} AudioPool;
extern AudioPool *D_004708CC;
extern char D_0046EA58[];
extern u8 *allocate_pool_block(s32, u32, const char *, s32);
extern void *memset_001258f8(void *, s32, u32);

void FUN_002a0060(void)
{
    AudioPool *pool;
    s32 cols, rows, j, i;
    pool = D_004708CC;
    cols = pool->column_count;
    rows = pool->row_count;
    if (rows != 0) {
        pool->entries = (AudioRecord **)allocate_pool_block(cols * sizeof(AudioRecord *), 0, D_0046EA58, 0x510);
        for (j = 0; j < cols; ++j) {
            pool->entries[j] = (AudioRecord *)allocate_pool_block(rows * sizeof(AudioRecord), 0, D_0046EA58, 0x512);
            memset_001258f8(pool->entries[j], 0, rows * sizeof(AudioRecord));
        }
        pool->row_handles = (s32 *)allocate_pool_block(rows * sizeof(s32), 0, D_0046EA58, 0x51E);
        for (i = 0; i < rows; ++i) {
            s32 i2;
            pool->row_handles[i] = -1;
            for (i2 = 0; i2 < cols; ++i2) {
                pool->entries[i2][i].handle = -1;
            }
        }
        goto done;
    }
    pool->entries = 0;
    pool->row_handles = 0;
    return;
done:
    return;
}
