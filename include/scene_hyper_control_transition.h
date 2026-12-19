#ifndef DBZ3_SCENE_HYPER_CONTROL_TRANSITION_H
#define DBZ3_SCENE_HYPER_CONTROL_TRANSITION_H

#include "tcb_scheduler.h"

void advance_hyper_control_task_when_ready(tcb_record *task);
void begin_hyper_control_setup_after_ready(tcb_record *task);
void advance_hyper_control_mode_two_transition(tcb_record *task);
void update_hyper_control_transition_timer_and_gate(tcb_record *task);
void advance_hyper_control_transition_after_fade(tcb_record *task);

#endif
