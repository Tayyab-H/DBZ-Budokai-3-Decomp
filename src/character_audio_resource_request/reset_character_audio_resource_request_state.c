#include "m2c_prelude.h"
typedef struct CharacterAudioResource_a0 CharacterAudioResource_a0;

/* 0x1c bytes; used by 1 functions; e.g. arg:00219390:arg0 */
struct CharacterAudioResource_a0 {
    u8 pad_0[0x8];
    s32 unk_8; /* 0x8 */
    s32 unk_C; /* 0xc */
    s32 unk_10; /* 0x10 */
    s16 unk_14; /* 0x14 */
    s16 unk_16; /* 0x16 */
    s32 unk_18; /* 0x18 */
};
typedef char dbz_size_check_CharacterAudioResource_a0[1 - 2 * (sizeof(CharacterAudioResource_a0) != 0x1c)];


M2C_UNK cleanup_audio_routes();

void reset_character_audio_resource_request_state(CharacterAudioResource_a0 *arg0, s32 arg1, s32 arg2) {
    s32 temp_a0;
    s32 temp_a0_2;

    temp_a0 = arg0->unk_8;
    if ((temp_a0 >= 0) && (temp_a0 < 5)) {
        cleanup_audio_routes(temp_a0);
    }
    temp_a0_2 = arg0->unk_8;
    if ((temp_a0_2 != 0) && (temp_a0_2 != 1)) {
        arg0->unk_8 = -1;
    }
    arg0->unk_C = 0;
    arg0->unk_10 = 0;
    arg0->unk_14 = -1;
    arg0->unk_16 = -1;
    arg0->unk_18 = 0xBF800000;
}
