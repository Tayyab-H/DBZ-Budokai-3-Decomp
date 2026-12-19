#include "m2c_prelude.h"

M2C_UNK free_00124bc8();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_records_by_masks();
extern s32 D_004704B8;
extern s32 D_004704BC;
extern u8 *D_004704C0;
extern u8 *D_004704C4;
extern u8 *D_004704C8;
extern u8 *D_004704CC;
extern u8 *D_004704D0;
extern u8 *D_004704D4;

void destroy_tcb_callback_slot_pool(void)
{
    s32 i;
    u8 *p;
    if (D_004704B8 > 0) {
        for (i = 0, p = D_004704D4; i < D_004704B8; i++, p += 0x5C) {
            if (*(s32 *)(p + 0xC) != 0) {
                retire_tcb_records_by_masks(*(s32 *)(p + 0x14), *(s32 *)(p + 0x18), 1);
            }
        }
        if (D_004704BC == 0) {
            free_00124bc8(D_004704C0);
            free_00124bc8(D_004704C4);
            free_00124bc8(D_004704C8);
            free_00124bc8(D_004704CC);
            free_00124bc8(D_004704D0);
            for (i = 0, p = D_004704D4; i < D_004704B8; i++, p += 0x5C) {
                free_00124bc8(*(u8 **)(p + 0x58));
            }
            free_00124bc8(D_004704D4);
        } else {
            release_pool_block(D_004704C0);
            release_pool_block(D_004704C4);
            release_pool_block(D_004704C8);
            release_pool_block(D_004704CC);
            release_pool_block(D_004704D0);
            for (i = 0, p = D_004704D4; i < D_004704B8; i++, p += 0x5C) {
                release_pool_block(*(u8 **)(p + 0x58));
            }
            release_pool_block(D_004704D4);
        }
        D_004704B8 = 0;
        D_004704BC = 0;
    }
}
