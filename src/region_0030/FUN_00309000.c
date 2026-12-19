#include "m2c_prelude.h"
#include "chooser_tcb.h"

s64 FUN_0027dab0();
extern void FUN_00308eb0();

void FUN_00309000(tcb_record *task) {
    void *arg0 = task;
    void *var_v1;

    if (((s64) (FUN_0027dab0(M2C_FIELD(arg0, s32 *, 0x30)) << 0x38) >> 0x38) >= 4) {
        var_v1 = &FUN_00308eb0;
        if (&FUN_00308eb0 == NULL) {
            var_v1 = NULL;
        }
        M2C_FIELD(arg0, M2C_UNK **, 0x1C) = var_v1;
    }
}
