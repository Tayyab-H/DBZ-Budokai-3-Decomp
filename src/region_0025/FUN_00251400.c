#include "m2c_prelude.h"
typedef struct Obj_0024BAB0_a0 Obj_0024BAB0_a0;

/* 0x60 bytes; used by 11 functions; e.g. arg:0024BAB0:arg0, arg:0024C250:arg0, arg:0024C900:arg0 */
struct Obj_0024BAB0_a0 {
    u8 pad_0[0x8];
    s8 * unk_8; /* 0x8 */
    u8 pad_C[0x34];
    s32 unk_40; /* 0x40 */
    s32 unk_44; /* 0x44 */
    s32 unk_48; /* 0x48 */
    s32 unk_4C; /* 0x4c */
    s32 unk_50; /* 0x50 */
    s32 unk_54; /* 0x54 */
    s32 unk_58; /* 0x58 */
    s32 unk_5C; /* 0x5c */
};
typedef char dbz_size_check_Obj_0024BAB0_a0[1 - 2 * (sizeof(Obj_0024BAB0_a0) != 0x60)];


M2C_UNK retire_tcb_record();
M2C_UNK set_character_render_scalar_disabled();
M2C_UNK set_record_word_0x38_to_minus_one();
extern u8 *D_0046FE54;

void FUN_00251400(Obj_0024BAB0_a0 *arg0) {
    s16 temp_a1;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;

    set_character_render_scalar_disabled(arg0->unk_8);
    temp_a0 = arg0->unk_48;
    if (temp_a0 != 0) {
        set_record_word_0x38_to_minus_one(temp_a0);
        arg0->unk_48 = 0;
    }
    temp_a0_2 = arg0->unk_4C;
    if (temp_a0_2 != 0) {
        set_record_word_0x38_to_minus_one(temp_a0_2);
        arg0->unk_4C = 0;
    }
    temp_a0_3 = M2C_FIELD(D_0046FE54, s32 *, 0x5C);
    if (temp_a0_3 != 0) {
        temp_a1 = M2C_FIELD(D_0046FE54, s16 *, 0x62);
        if (temp_a1 == M2C_FIELD(arg0->unk_8, s32 *, 0x1350)) {
            set_record_word_0x38_to_minus_one(temp_a0_3, temp_a1);
            M2C_FIELD(D_0046FE54, s32 *, 0x5C) = 0;
        }
    }
    temp_a0_4 = arg0->unk_40;
    if (temp_a0_4 != 0) {
        retire_tcb_record(temp_a0_4);
        arg0->unk_40 = 0;
    }
}
