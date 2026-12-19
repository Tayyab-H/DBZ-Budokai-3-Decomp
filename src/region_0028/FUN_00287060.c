#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;
typedef void (*StageMenuTick)(tcb_record *);

void FUN_002861b0(void *);
extern f32 D_004703BC;

void FUN_00287060(tcb_record *record) {
    u8 *arg0 = (u8 *)record;
    f32 temp_f1;
    u8 *temp_s0;

    temp_s0 = M2C_FIELD(arg0, u8 **, 0x30);
    FUN_002861b0(temp_s0);
    temp_f1 = M2C_FIELD(temp_s0, f32 *, 0x28C) - D_004703BC;
    M2C_FIELD(temp_s0, f32 *, 0x28C) = temp_f1;
    if (temp_f1 <= 0.0f) {
        M2C_FIELD(temp_s0, s8 *, 0x262) = 5;
        M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    }
}
