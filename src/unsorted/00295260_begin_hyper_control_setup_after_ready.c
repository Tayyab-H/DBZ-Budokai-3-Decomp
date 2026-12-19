#include "scene_hyper_control_transition.h"
#include "scene_hyper_control_readiness.h"
#include "tcb_scheduler.h"
#include <stdint.h>

typedef struct SetupBlock {
    uint32_t words[4];
} SetupBlock;
extern SetupBlock D_00453DC0;
extern uint32_t D_005AA5A0[];
extern uint32_t D_005AA5CC[];
extern uint32_t D_005AA5D8[];
extern uint32_t D_005AA5E4[];
extern void FUN_00291bf0(void);
extern uint32_t FUN_0022bf80(uint32_t);
extern void run_scene_hyper_control_controller(tcb_record *);
extern void FUN_0028ee90(void *, void *, void *, void *, const void *,
                         uint32_t, uint32_t, uint32_t);

void begin_hyper_control_setup_after_ready(tcb_record *task)
{
    SetupBlock setup;
    FUN_00291bf0();
    if (FUN_0022bf80(D_005AA5E4[0]) == 0xffu) {
        setup = D_00453DC0;
        FUN_0028ee90(D_005AA5A0, D_005AA5CC, D_005AA5D8, D_005AA5E4,
                    &setup, 0x9200u, 0x20000u, 0x300000u);
        {
            uint32_t callback = (uint32_t)run_scene_hyper_control_controller;
            *(uint32_t *)((uint8_t *)task + 0x1c) = callback == 0 ? 0 : callback;
        }
    }
}
