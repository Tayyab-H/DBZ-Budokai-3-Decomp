#include "m2c_prelude.h"
typedef struct Character_a0 Character_a0;
typedef struct Character_a0_B88 Character_a0_B88;

/* 0x2018 bytes; used by 38 functions; e.g. arg:001D9760:arg0, arg:001D9760:arg1, arg:00245A80:arg0 */
struct Character_a0 {
    u8 pad_0[0x44];
    f32 unk_44; /* 0x44 */
    u8 pad_48[0x8c];
    f32 unk_D4; /* 0xd4 */
    u8 pad_D8[0x57c];
    f32 unk_654; /* 0x654 */
    u8 pad_658[0x518];
    s32 unk_B70; /* 0xb70 */
    u8 pad_B74[0x14];
    Character_a0_B88 * unk_B88; /* 0xb88 */
    u8 pad_B8C[0x10];
    s32 unk_B9C; /* 0xb9c */
    u8 pad_BA0[0x10c];
    s16 unk_CAC; /* 0xcac */
    u8 pad_CAE[0x6];
    s16 unk_CB4; /* 0xcb4 */
    s16 unk_CB6; /* 0xcb6 */
    u8 pad_CB8[0x5];
    s8 unk_CBD; /* 0xcbd */
    u8 pad_CBE[0x692];
    s32 unk_1350; /* 0x1350 */
    s8 * unk_1354; /* 0x1354 */
    Character_a0 * unk_1358; /* 0x1358 */
    u8 pad_135C[0x48];
    s16 unk_13A4; /* 0x13a4 */
    u8 pad_13A6[0x3fe];
    s32 unk_17A4; /* 0x17a4 */
    u8 pad_17A8[0x4];
    s32 unk_17AC; /* 0x17ac */
    u8 pad_17B0[0x10];
    f32 unk_17C0; /* 0x17c0 */
    u8 pad_17C4[0xc];
    f32 unk_17D0; /* 0x17d0 */
    f32 unk_17D4; /* 0x17d4 */
    u8 pad_17D8[0x25a];
    s16 unk_1A32; /* 0x1a32 */
    s16 unk_1A34; /* 0x1a34 */
    s16 unk_1A36; /* 0x1a36 */
    s16 unk_1A38; /* 0x1a38 */
    u8 pad_1A3A[0x6];
    f32 unk_1A40; /* 0x1a40 */
    u8 pad_1A44[0x78];
    s16 unk_1ABC; /* 0x1abc */
    u8 pad_1ABE[0x23e];
    s32 unk_1CFC; /* 0x1cfc */
    u8 pad_1D00[0x1e8];
    s32 unk_1EE8; /* 0x1ee8 */
    u8 pad_1EEC[0x10c];
    s8 unk_1FF8; /* 0x1ff8 */
    u8 pad_1FF9[0x15];
    s8 unk_200E; /* 0x200e */
    u8 pad_200F[0x6];
    s8 unk_2015; /* 0x2015 */
    u8 pad_2016[0x2];
};
typedef char dbz_size_check_Character_a0[1 - 2 * (sizeof(Character_a0) != 0x2018)];


void set_character_pair_link(Character_a0 *arg0, Character_a0 *arg1) {
    Character_a0 *temp_a2;
    s16 temp_a1;
    s16 temp_a3;

    if ((arg1 != NULL) && (arg0->unk_1358 != arg1)) {
        temp_a3 = arg0->unk_13A4;
        arg0->unk_13A4 = arg1->unk_13A4;
        arg1->unk_13A4 = temp_a3;
        arg0->unk_1358 = arg1;
        arg0->unk_2015 = 1;
        return;
    }
    temp_a2 = arg0->unk_1358;
    if (temp_a2 != NULL) {
        temp_a1 = arg0->unk_13A4;
        arg0->unk_13A4 = temp_a2->unk_13A4;
        temp_a2->unk_13A4 = temp_a1;
        arg0->unk_1358 = NULL;
        arg0->unk_2015 = 0;
    }
}
