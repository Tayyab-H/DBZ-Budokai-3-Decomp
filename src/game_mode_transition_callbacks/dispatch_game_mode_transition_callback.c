#include <stdint.h>

#include "game_mode_runtime_init.h"
#include "scene_effect_context_update.h"
#include "tcb_scheduler.h"

extern volatile int8_t D_004B4BB1[];
extern volatile int8_t D_004B4BB2[];

extern void FUN_001eb250(void *task_context);
extern void FUN_001eb760(void *task_context);
extern void FUN_001ecea0(void *task_context);
extern void FUN_001ee920(void *task_context);
extern void FUN_001eb9a0(void *task_context);
extern void FUN_001ebb90(void *task_context);
extern void FUN_001ec250(void *task_context);
extern void FUN_001ec9e0(void *task_context);
extern void FUN_001ee150(void *task_context);
extern void FUN_001eb070(void *task_context);
extern void FUN_001ebe50(void *task_context);
extern void FUN_001ec0a0(void *task_context);
extern void FUN_001ec840(void *task_context);
extern void FUN_001ecd10(void *task_context);
extern void FUN_001edd00(void *task_context);
extern void FUN_001edf90(void *task_context);
extern void FUN_001eeaf0(void *task_context);
extern void FUN_001eecd0(void *task_context);
extern void FUN_001b0ec0(void);
extern void FUN_002d1980(void);
extern void FUN_0026e3b0(void);
extern void FUN_002e0e50(void);
extern void FUN_002b96f0(void);
extern void FUN_002c3e40(void);
extern void FUN_00269730(void);
extern void FUN_0029ccc0(void);
extern void FUN_00264e30(void);
extern void FUN_001eaf90(void *task_context);
extern void FUN_001ebd90(void *task_context);
extern void FUN_001ebfe0(void *task_context);
extern void FUN_001ec770(void *task_context);
extern void FUN_001ecc50(void *task_context);
extern void FUN_001edc00(void *task_context);
extern void FUN_001eded0(void *task_context);
extern void FUN_001eea90(void *task_context);
extern void FUN_001eec70(void *task_context);
extern void FUN_001eae70(void *task_context);
extern void FUN_001ebca0(void *task_context);
extern void FUN_001ebef0(void *task_context);
extern void FUN_001ec680(void *task_context);
extern void FUN_001ecb60(void *task_context);
extern void FUN_001edac0(void *task_context);
extern void FUN_001edde0(void *task_context);
extern void FUN_001ec5e0(void *task_context);
extern void FUN_001ed150(void *task_context);
extern void FUN_001ed300(void *task_context);
extern void FUN_001ed9e0(void *task_context);
extern void FUN_00307430(void);
extern void FUN_00304e70(void);
extern void FUN_00298ea0(void);
extern void FUN_002ec620(void);
extern void FUN_001ec520(void *task_context);
extern void FUN_001ed0c0(void *task_context);
extern void FUN_001ed270(void *task_context);
extern void FUN_001ed880(void *task_context);
extern void FUN_002ecb90(void);
extern void FUN_002ecb10(void);
extern void FUN_001ec430(void *task_context);
extern void FUN_001ed020(void *task_context);
extern void FUN_001ed1d0(void *task_context);
extern void FUN_001ed740(void *task_context);
extern void FUN_001ed6a0(void *task_context);
extern void FUN_001ed4c0(void *task_context);
extern void FUN_001ed600(void *task_context);
extern void FUN_001ed430(void *task_context);
extern void FUN_0030f0e0(void);
extern void FUN_003070a0(void);
extern void FUN_0012d900(int32_t route_index);
extern int call_sif_rpc_operation_0x21(uint32_t input_word);
extern int call_sif_rpc_operation_0x14(uint32_t input_word);
extern void begin_fade_decrement_with_callbacks(
    int32_t fade_mode, void (*completion_callback)(void),
    void (*per_frame_callback)(float value));
extern void FUN_003107e0(int16_t value);
extern void FUN_0030f220(void);
extern void FUN_00307170(void);
extern void FUN_002a8e40(void);
extern void FUN_001f0820(void);
extern void FUN_00310900(void);
extern void FUN_0030f260(void);
extern void FUN_003071c0(void);
extern void FUN_00299000(void);
extern void FUN_0029cdf0(void);
extern void FUN_002b9850(void);
extern void FUN_00267d60(void);
extern void FUN_001b13f0(int32_t value);
extern void FUN_00269980(void);
extern void FUN_002d1d40(void);
extern void FUN_002d1cc0(void);
extern void FUN_00143f20(float value, int32_t argument_1, int32_t argument_2);
extern void FUN_00143d60(uint32_t argument_0, uint32_t argument_1,
                         uint32_t argument_2, uint32_t argument_3);
extern void begin_fade_increment_with_callbacks(
    int32_t fade_mode, void (*completion_callback)(void),
    void (*per_frame_callback)(float value));
extern void FUN_001b10d0(uint32_t first, uint32_t second);
extern void FUN_001b1090(void);
extern void FUN_002d1ae0(int8_t mode_parameter);
extern void FUN_00269820(int16_t mode_parameter, int32_t zero);
extern void FUN_00264ee0(int16_t mode_parameter);
extern void FUN_0026e330(void);
extern void FUN_002e1870(void);
extern void FUN_002b9790(int16_t mode_parameter, int32_t zero);
extern void FUN_002c4010(void);
extern void FUN_0029cdb0(void);
extern void queue_scene_effect_resource_pair(void);
extern void FUN_00269980(void);
extern void FUN_00264fb0(void);
extern void FUN_0026e4a0(void);
extern void FUN_002e18d0(void);
extern void FUN_002b9850(void);
extern void FUN_002c4140(void);
extern void FUN_0029cdf0(void);
extern void FUN_003074c0(void);
extern void FUN_001b13f0(int32_t value);
extern void FUN_00304fb0(uint32_t value);
extern void FUN_001ea480(void);
extern void FUN_002e2210(void);
extern void FUN_00299000(void);
extern void FUN_002ec7d0(void);
extern void FUN_00267d60(void);
extern void FUN_00267c40(int8_t first, int8_t second);
extern void FUN_00307470(void);
extern void FUN_002e21c0(void);
extern void FUN_00304f50(void);
extern void FUN_00298fc0(void);
extern void FUN_002ecac0(void);
extern void FUN_002e8400(void);
extern void FUN_002e21c0(void);
extern void FUN_002e2210(void);
extern void FUN_002ea080(void);
extern void FUN_002e8470(void);
extern void FUN_002e84e0(void);
extern void FUN_002ec710(uint32_t value);

/* 0x001EAC20: advance the reset/mode handoff and install the next task callback. */
void advance_game_mode_transition_callback(void *task_context);


/* 0x001EAD10: install the handoff callback, then initialize or dispatch a mode. */
void run_game_mode_transition_callback(void *task_context);


/* 0x001EADD0: install the preceding callback and dispatch secondary scene mode. */
void dispatch_game_mode_transition_callback(void *task_context)
{
  GameModeRuntimeTask *task = (GameModeRuntimeTask *) task_context;
  void (*next_callback)(void *);
  int new_var;
  if (D_004B4BB1[0] != 0)
  {
    initialize_game_mode_runtime(D_004B4BB2[0]);
    new_var = 1;
  }
  else
  {
    new_var = 0;
  }
  if ((new_var == 0) && (g_mode_runtime_reset_word_00470600 != -1))
  {
    next_callback = run_game_mode_transition_callback;
    if (next_callback == 0)
    {
      next_callback = 0;
    }
    task->callback_1c = next_callback;
    switch (g_mode_runtime_reset_word_00470600)
    {
    case 24:
      dispatch_secondary_scene_runtime_mode();
    case 5:
      break;
    }
  }
}




/* 0x003107D0 is a return instruction followed by a nop. */
void empty_game_mode_transition_hook(void);


/* 0x001EB5B0: transition out of active mode 0x18. */
void dispatch_scene_mode_0x18_transition_callback(void *task_context);


/* 0x001EE6D0: transition out of active mode 5 to another game mode. */
void dispatch_game_mode_5_transition_callback(void *task_context);


/* 0x001EB4E0: continue the scene-mode handoff and start selected subsystems. */
void dispatch_scene_mode_0x18_followup_callback(void *task_context);


/* 0x001EE530: continue the mode-5 handoff through its mode-specific helpers. */
void dispatch_game_mode_5_followup_callback(void *task_context);


/* 0x001EB3F0: consume the mode request and continue the scene-mode handoff. */
void advance_scene_mode_runtime_handoff(void *task_context);


/* 0x001EE320: consume a mode request, update submode state, and continue. */
void advance_game_mode_runtime_handoff(void *task_context);


/* 0x001EB330: process the next mode after entering mode 0x19. */
void handle_mode_0x19_transition(void *task_context);


/* 0x001EB830: process the next mode after entering mode 0x17. */
void handle_mode_0x17_transition(void *task_context);


/* 0x001ECF70: transition out of the mode-0x0e route. */
void handle_mode_0x0e_transition(void *task_context);


/* 0x001EE9E0: transition out of mode 4. */
void handle_mode_0x04_transition(void *task_context);


/* 0x001EBA50: transition out of mode 0x16. */
void handle_mode_0x16_transition(void *task_context);


/* 0x001EBC20: transition out of mode 0x1c. */
void handle_mode_0x1c_transition(void *task_context);


/* 0x001EC340: transition out of mode 0x13. */
void handle_mode_0x13_transition(void *task_context);


/* 0x001ECAB0: transition out of mode 0x10. */
void handle_mode_0x10_transition(void *task_context);


/* 0x001EE250: transition out of mode 6. */
void handle_mode_0x06_transition(void *task_context);


/* 0x001EB250: continue the mode-0x19 route after the reset handshake. */
void dispatch_mode_0x19_followup(void *task_context);


/* 0x001EB760: continue the mode-0x17 route after the reset handshake. */
void dispatch_mode_0x17_followup(void *task_context);


/* 0x001ECEA0: continue the mode-0x0e route after the reset handshake. */
void dispatch_mode_0x0e_followup(void *task_context);


/* 0x001EE920: continue the mode-4 route after the reset handshake. */
void dispatch_mode_0x04_followup(void *task_context);


/* 0x001EB9A0: continue the mode-0x16 route after the reset handshake. */
void dispatch_mode_0x16_followup(void *task_context);


/* 0x001EBB90: continue the mode-0x1c route after the reset handshake. */
void dispatch_mode_0x1c_followup(void *task_context);


/* 0x001EC250: continue the mode-0x13 route after the reset handshake. */
void dispatch_mode_0x13_followup(void *task_context);


/* 0x001EC9E0: continue the mode-0x10 route after the reset handshake. */
void dispatch_mode_0x10_followup(void *task_context);


/* 0x001EE150: continue the mode-6 route after the reset handshake. */
void dispatch_mode_0x06_followup(void *task_context);


/* 0x001EB130: consume a request and hand off mode 0x1A/5/0x18. */
void advance_mode_0x1a_handoff(void *task_context);


/* 0x001EB670: consume a request and hand off mode 5 or 0x18. */
void advance_mode_0x17_handoff(void *task_context);


/* 0x001EB8E0: consume a request and hand off mode 5. */
void advance_mode_0x16_handoff(void *task_context);


/* 0x001EBAF0: mode-0x1C callback; this target stores the exchanged words in a different order. */
void advance_mode_0x1c_handoff(void *task_context);


/* 0x001EC140: consume a request and select mode 0x15/0x14/5 callbacks. */
void advance_mode_0x13_handoff(void *task_context);


/* 0x001EC8F0: consume a request and select mode 0x11/5 callbacks. */
void advance_mode_0x10_handoff(void *task_context);


/* 0x001ECDB0: consume a request and select mode 0x0F/5 callbacks. */
void advance_mode_0x0e_handoff(void *task_context);


/* 0x001EE040: consume a request and select mode 8/7/5 callbacks. */
void advance_mode_0x06_handoff(void *task_context);


/* 0x001EE820: consume a request and set the mode-3/2 input word. */
void advance_mode_0x04_handoff(void *task_context);


/* 0x001EB070: follow the mode-0x1A request into mode 0x1B or 0x18. */
void follow_mode_0x1a_request(void *task_context);


/* 0x001EBE50: follow mode 0x15 into mode 0x13. */
void follow_mode_0x15_request(void *task_context);


/* 0x001EC0A0: follow mode 0x14 into mode 0x13. */
void follow_mode_0x14_request(void *task_context);


/* 0x001EC840: follow mode 0x11 into mode 0x12 or mode 5. */
void follow_mode_0x11_request(void *task_context);


/* 0x001ECD10: follow mode 0x0F into mode 0x0E. */
void follow_mode_0x0f_request(void *task_context);


/* 0x001EDD00: follow mode 8 into the next mode-specific request. */
void follow_mode_0x08_request(void *task_context);


/* 0x001EDF90: follow mode 7 into mode 8 or mode 6. */
void follow_mode_0x07_request(void *task_context);


/* 0x001EEAF0: tick the mode-3 countdown and begin its fade transition. */
void tick_mode_0x03_fade(void *task_context);


/* 0x001EECD0: continue the mode-2 request while it remains pending. */
void follow_mode_0x02_request(void *task_context);


/* 0x001EAF90: dispatch the mode-0x1A request after the reset gate opens. */
void dispatch_mode_0x1a_followup(void *task_context);


/* 0x001EBD90: dispatch mode 0x15's mode-0x13 or mode-5 request. */
void dispatch_mode_0x15_followup(void *task_context);


/* 0x001EBFE0: dispatch mode 0x14's mode-0x13 or mode-5 request. */
void dispatch_mode_0x14_followup(void *task_context);


/* 0x001EC770: dispatch mode 0x11's mode-0x12 or mode-5 request. */
void dispatch_mode_0x11_followup(void *task_context);


/* 0x001ECC50: dispatch mode 0x0F's mode-0x0E or mode-5 request. */
void dispatch_mode_0x0f_followup(void *task_context);


/* 0x001EDC00: dispatch the mode-8 request through its four observed routes. */
void dispatch_mode_0x08_followup(void *task_context);


/* 0x001EDED0: dispatch mode 7's mode-8 or mode-6 request. */
void dispatch_mode_0x07_followup(void *task_context);


/* 0x001EEA90: complete the mode-3 fade when a reset request is pending. */
void finish_mode_0x03_fade(void *task_context);


/* 0x001EEC70: complete the mode-2 fade when a reset request is pending. */
void finish_mode_0x02_fade(void *task_context);


/* 0x001EAE70: consume the mode-0x1A request and install its next callback. */
void advance_mode_0x1a_branch_handoff(void *task_context);


/* 0x001EBCA0: consume the mode-0x15 branch and continue mode 0x13. */
void advance_mode_0x13_from_mode_0x15_handoff(void *task_context);


/* 0x001EBEF0: consume the mode-0x14 branch and continue mode 0x13. */
void advance_mode_0x13_from_mode_0x14_handoff(void *task_context);


/* 0x001EC680: consume the mode-0x11 branch and route mode 0x12. */
void advance_mode_0x12_handoff(void *task_context);


/* 0x001ECB60: consume the mode-0x0F branch and continue mode 0x0E. */
void advance_mode_0x0e_from_mode_0x0f_handoff(void *task_context);


/* 0x001EDAC0: consume the mode-8 branch and select its mode-specific callback. */
void advance_mode_0x0c_group_handoff(void *task_context);


/* 0x001EDDE0: consume the mode-7 branch and continue mode 8 or mode 6. */
void advance_mode_0x08_group_handoff(void *task_context);


/* 0x001EC5E0: follow a mode-0x12 request into mode 0x11. */
void follow_mode_0x12_request(void *task_context);


/* 0x001ED150: follow a mode-0x0C request and continue mode 6 cleanup. */
void follow_mode_0x0c_request(void *task_context);


/* 0x001ED300: follow a mode-0x0B request and continue mode 0x0C setup. */
void follow_mode_0x0b_request(void *task_context);


/* 0x001ED9E0: follow a mode-9 request through modes 10/8/6. */
void follow_mode_0x09_request(void *task_context);


/* 0x001EC520: dispatch the mode-0x12 request into mode 0x11. */
void dispatch_mode_0x12_followup(void *task_context);


/* 0x001ED0C0: dispatch the mode-0x0C request into mode 6 cleanup. */
void dispatch_mode_0x0c_followup(void *task_context);


/* 0x001ED270: dispatch the mode-0x0B request into mode-0x0C setup. */
void dispatch_mode_0x0b_followup(void *task_context);


/* 0x001ED880: dispatch story-mode requests, including the STORY OVER path. */
void dispatch_mode_0x09_followup(void *task_context);


/* 0x001EC430: consume mode 0x11 state and continue its transition route. */
void advance_mode_0x11_handoff(void *task_context);


/* 0x001ED020: exchange mode request words for the mode-6 cleanup route. */
void advance_mode_0x06_cleanup_handoff(void *task_context);


/* 0x001ED1D0: exchange request words and continue the mode-0x0B route. */
void advance_mode_0x0b_handoff(void *task_context);


/* 0x001ED740: consume story-mode request words and install the next phase. */
void advance_story_mode_handoff(void *task_context);


/* 0x001ED6A0: follow the mode-10 branch into its mode-8 request. */
void follow_mode_0x0a_request(void *task_context);


/* 0x001ED4C0: follow the mode-0x0D branch through mode-6 cleanup. */
void follow_mode_0x0d_request(void *task_context);


/* 0x001ED600: dispatch the mode-0x0A branch into mode 8. */
void dispatch_mode_0x08_from_mode_0x0a_followup(void *task_context);


/* 0x001ED430: dispatch the mode-0x0D branch into mode-6 cleanup. */
void dispatch_mode_0x06_from_mode_0x0d_followup(void *task_context);


/* 0x001ED380: consume the pending mode request and retire its temporary TCB. */
void finish_mode_0x06_request(void *task_context);


/* 0x001ED540: finish the mode-8 request, then dispatch its common transition. */
void finish_mode_0x08_request(void *task_context);


/* 0x001EED50: exchange the mode request and continue through 0x002E8400. */
void finish_game_mode_dispatch_after_2e8400(void *task_context);


/* 0x001EEDF0: advance the request through 0x002E21C0. */
void continue_game_mode_dispatch_after_2e21c0(void *task_context);


/* 0x001EEE70: advance a non-sentinel request through 0x002E2210. */
void continue_game_mode_dispatch_after_2e2210(void *task_context);


/* 0x001EEEF0: exchange the mode request and dispatch through 0x002EA080. */
void finish_game_mode_dispatch_after_2ea080(void *task_context);


/* 0x001EEF90: advance the request through 0x002E8470. */
void continue_game_mode_dispatch_after_2e8470(void *task_context);


/* 0x001EF010: advance a non-sentinel request through 0x002E84E0. */
void continue_game_mode_dispatch_after_2e84e0(void *task_context);

