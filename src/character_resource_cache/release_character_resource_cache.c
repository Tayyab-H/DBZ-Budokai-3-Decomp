#include "m2c_prelude.h"
typedef struct CharacterResourceCacheRecord CharacterResourceCacheRecord;

/* 0xb0 bytes; used by 1 functions; e.g. arg:001C9F30:arg0, arg:001CA8A0:arg0>0x4 */
struct CharacterResourceCacheRecord {
    u8 pad_0[0x80];
    s8 * cache_entry; /* 0x80 */
    s8 * relocated_resource_payload; /* 0x84 */
    u8 pad_88[0x8];
    s32 file_request; /* 0x90 */
    u8 pad_94[0xc];
    s32 reference_count; /* 0xa0 */
    s8 * previous; /* 0xa4 */
    s8 * next; /* 0xa8 */
    u8 pad_AC[0x4];
};
typedef char dbz_size_check_CharacterResourceCacheRecord[1 - 2 * (sizeof(CharacterResourceCacheRecord) != 0xb0)];


M2C_UNK release_file_request();
M2C_UNK release_pool_block();

void release_character_resource_cache(CharacterResourceCacheRecord *arg0) {
    s32 temp_a0_2;
    s32 temp_v1;
    s8 *temp_a0;
    s8 *temp_v0;
    s8 *temp_v1_2;
    s8 *temp_v1_3;

    if (arg0 != NULL) {
        temp_v1 = arg0->reference_count - 1;
        arg0->reference_count = temp_v1;
        if (temp_v1 <= 0) {
            temp_a0 = arg0->relocated_resource_payload;
            if (temp_a0 != NULL) {
                release_pool_block(temp_a0);
            } else {
                temp_a0_2 = arg0->file_request;
                if (temp_a0_2 != 0) {
                    release_file_request(temp_a0_2, 0);
                }
            }
            temp_v1_2 = arg0->previous;
            if (temp_v1_2 != NULL) {
                M2C_FIELD(temp_v1_2, s8 **, 0xA8) = (s8 *) arg0->next;
            }
            temp_v1_3 = arg0->next;
            if (temp_v1_3 != NULL) {
                M2C_FIELD(temp_v1_3, s8 **, 0xA4) = (s8 *) arg0->previous;
            }
            temp_v0 = arg0->cache_entry;
            if (arg0 == M2C_FIELD(temp_v0, s8 **, 4)) {
                M2C_FIELD(temp_v0, s8 **, 4) = (s8 *) arg0->next;
            }
            release_pool_block((s8 *) arg0);
        }
    }
}
