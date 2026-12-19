#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;
typedef void (*StageMenuTick)(tcb_record *);

M2C_UNK FUN_00284aa0();
M2C_UNK FUN_00285ef0();
void FUN_002861b0(void *);

void FUN_002870d0(tcb_record *record) {
    u8 *arg0 = (u8 *)record;
    u8 *temp_s0;

    temp_s0 = M2C_FIELD(arg0, u8 **, 0x30);
    FUN_00284aa0(temp_s0);
    FUN_002861b0(temp_s0);
    FUN_00285ef0(temp_s0);
}
