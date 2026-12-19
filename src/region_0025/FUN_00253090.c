#include "m2c_prelude.h"
typedef struct Obj_00252D00_a1 Obj_00252D00_a1;
typedef struct Obj_00252D00_a1_2C Obj_00252D00_a1_2C;

/* 0x30 bytes; used by 11 functions; e.g. arg:00252D00:arg1, arg:00252D50:arg1, arg:00252E20:arg1 */
struct Obj_00252D00_a1 {
    u8 pad_0[0x20];
    s32 unk_20; /* 0x20 */
    u8 pad_24[0x8];
    Obj_00252D00_a1_2C * unk_2C; /* 0x2c */
};
typedef char dbz_size_check_Obj_00252D00_a1[1 - 2 * (sizeof(Obj_00252D00_a1) != 0x30)];

/* 0x18 bytes; used by 11 functions; e.g. arg:00252D00:arg1>0x2c, arg:00252D50:arg1>0x2c, arg:00252E20:arg1>0x2c */
struct Obj_00252D00_a1_2C {
    s32 unk_0; /* 0x0 */
    s32 unk_4; /* 0x4 */
    s32 unk_8; /* 0x8 */
    s32 unk_C; /* 0xc */
    s32 unk_10; /* 0x10 */
    s32 unk_14; /* 0x14 */
};
typedef char dbz_size_check_Obj_00252D00_a1_2C[1 - 2 * (sizeof(Obj_00252D00_a1_2C) != 0x18)];


M2C_UNK register_bg_callback_record_for_index();
M2C_UNK register_dynamic_callback_record_for_index();
M2C_UNK register_global_callback_record_for_context_index();
M2C_UNK register_ground_callback_record_for_index();
M2C_UNK register_static_callback_record_for_index();

s32 FUN_00253090(s32 arg0, Obj_00252D00_a1 *arg1) {
    Obj_00252D00_a1_2C *temp_v1;
    s32 temp_a0;
    s32 temp_v1_2;

    temp_v1 = arg1->unk_2C;
    temp_a0 = temp_v1->unk_0;
    temp_v1_2 = temp_v1->unk_4;
    switch (temp_v1_2) {                            /* irregular */
    case 0:
        register_global_callback_record_for_context_index(temp_a0);
        break;
    case 1:
        register_ground_callback_record_for_index(temp_a0);
        break;
    case 2:
        register_static_callback_record_for_index(temp_a0);
        break;
    case 3:
        register_bg_callback_record_for_index(temp_a0);
        break;
    case 4:
        register_dynamic_callback_record_for_index(temp_a0);
        break;
    }
    return 1;
}
