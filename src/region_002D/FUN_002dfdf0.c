#include "m2c_prelude.h"

M2C_UNK FUN_002dfbc0();
M2C_UNK get_audio_route_state();

typedef struct tcb_record tcb_record;

void FUN_002dfdf0(tcb_record *task) {
    (void)task;
    get_audio_route_state(0);
    FUN_002dfbc0();
}
