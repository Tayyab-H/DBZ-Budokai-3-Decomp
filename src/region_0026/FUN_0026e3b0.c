#include "m2c_prelude.h"

M2C_UNK FUN_002b5ef0();
M2C_UNK FUN_002c04b0();
M2C_UNK FUN_002e3ef0();
M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_records_by_masks();
extern void *D_004707E0;
extern s32 D_0058F5D0[];

void FUN_0026e3b0(void)
{
    s32 i;
    s32 offset;
    s32 count;
    s32 *work;
    s32 request;
    void *block;

    FUN_002c04b0(*((s32 *) ((u8 *) D_004707E0 + 0x20)));
    FUN_002b5ef0();
    FUN_002e3ef0();
    retire_tcb_records_by_masks(0x200, 1, 0);

    i = 0;
    offset = 0;
    do {
        request = *((s32 *) ((u8 *) D_004707E0 + offset));
        if (request != 0) {
            release_file_request(request, 0);
        }
        offset += 4;
        i++;
    } while (i < 3);

    count = 0;
    if (0 < D_0058F5D0[0]) {
        work = D_0058F5D0;
        do {
            release_file_work_reference(work[1]);
            count++;
            work++;
        } while (count < D_0058F5D0[0]);
    }

    block = *((void **) ((u8 *) D_004707E0 + 0x270));
    if (block != 0) {
        release_pool_block(block);
    }
    release_pool_block(D_004707E0);
    D_004707E0 = 0;
}
