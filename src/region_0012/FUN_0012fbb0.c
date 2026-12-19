#include "m2c_prelude.h"

M2C_UNK sceGsSyncPath_00100e78();
M2C_UNK wait_for_dma_queue_idle();

void FUN_0012fbb0(void) {
    wait_for_dma_queue_idle(0);
    sceGsSyncPath_00100e78(0, 0);
}
