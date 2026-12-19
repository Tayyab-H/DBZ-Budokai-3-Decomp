#include "character_audio_resource_request.h"

#include "audio_routes.h"
#include "character_animation_action_record.h"
#include "character_animation_state.h"
#include "render_data_context.h"
#include "tcb_scheduler.h"

#include <stdint.h>

extern const uint8_t g_animation_variant_definition_data[];
extern uint32_t advance_pseudorandom_state(int32_t step_count);
extern uint32_t next_default_context_random31(void);
extern void FUN_00144430(int32_t *record);
extern void FUN_001e9b00(float transition_start, float transition_end,
                         int32_t character_group, int32_t action_id,
                         int32_t flags, int32_t *active_action_record);
/* Target 0x001DA150. Mark all four words of the per-character action record
 * as empty before the character's animation/action state is initialized. */
void reset_character_animation_action_record(void *character_state)
{
    CharacterAnimationActionRecord *const action_record =
        (CharacterAnimationActionRecord *)(void *)
            ((uint8_t *)character_state + 0x1a70u);

    action_record->active_action = -1;
    action_record->unknown_04 = -1;
    action_record->unknown_08 = -1;
    action_record->unknown_0c = -1;
}

/* Target 0x00219390. Release a pending route when its selector is one of the
 * five configured routes, then clear the request record's observed state. */
void reset_character_audio_resource_request_state(
    CharacterAudioResourceRequestRecord *record);


/* Target 0x00219650. Mode zero resets request slots 2 through 4; a nonzero
 * mode resets all five active slots and the adjacent shared request record. */
void reset_character_audio_resource_requests(int32_t reset_all);


/* Target 0x00219790. Reset per-record gain factors for the selected
 * character slots, then restore the shared route gains from global values. */
void reset_character_audio_route_gains(int32_t reset_all);


/* Target 0x00219A80. Install the five per-route request defaults, enable
 * routes 2 through 4, and clear the adjacent shared request state. */
void initialize_character_audio_resource_requests(void);


/* Target 0x00219880. Reset routes 2..4 and retire their fade tasks. If the
 * signed mode at render-data +0x7e6 is negative, re-arm the selected route's
 * ADX fade task when a route index is pending. Otherwise dispatch the table
 * resource selected by that mode. The 0x44f494 table is still only identified
 * by its use as a pointer table; its semantic owner is unresolved. */
void teardown_character_audio_resource_requests(void);


/* Target 0x00218F00. Apply or cancel a resource request on the current audio
 * route. When switching the active route, fade the two request records in
 * opposite directions and remember which route is pending. The shared route
 * records overlap the 0x5c4 and 0x5e4 render-data regions. */
void dispatch_character_audio_fade_resource(uint32_t resource_key);


/* Target 0x002186D0. Interpolate a route gain over the fade duration, apply
 * the scaled route gain, and advance request state 1/2 to state 3. On fade
 * completion, a fade to zero resets the associated request before the TCB is
 * retired; a fade to one simply retires the TCB. */
void update_character_audio_fade_task(CharacterAudioFadeTaskContext *task);


/* Target 0x00218C40. Reuse the route's fade TCB when present or register one,
 * then replace its route pointer, starting gain, destination bits, elapsed
 * time, and duration. The scalar arguments are kept as words because the
 * target stores their incoming IEEE-754 representations directly. */
void configure_character_audio_fade_task(
    uint32_t destination_gain_bits, uint32_t duration_bits,
    CharacterAudioResourceRequestRecord *record);


/* Target 0x00218CD0. Select a resource from the current animation-mode
 * variant row, request it on the automatic route, then advance the shared
 * route transition and restore its gain factor. Negative selections use the
 * default runtime-context random stream. */
int32_t select_character_audio_variant_and_request(
    int32_t variant_index, int32_t requested_selection);


/* Target 0x00218E50. Reuse or create the pending route's ADX fade task,
 * configure it to fade from the route's current factor to zero over 120
 * frames, store it on the route record, and clear the pending-route slot. */
void configure_pending_character_audio_route_fade(void);


/* Target 0x00219270. Negative modes fade the pending route down and clear
 * its selector. Nonnegative modes index the mode-to-resource table and pass
 * the selected resource key to the shared fade dispatcher. */
void dispatch_character_audio_fade_mode(int32_t mode);


/* Target 0x00219870. Clear the shared slot for the ADX stop-check TCB. */
void clear_character_audio_stop_check_task(void)
{
    g_character_audio_stop_check_task_00470670 = (tcb_record *)0;
}

/* Target 0x00219A10. Retire the ADX stop-check TCB if one is registered,
 * then clear its shared pointer slot. */
void retire_character_audio_stop_check_task(void)
{
    tcb_record *const task = g_character_audio_stop_check_task_00470670;

    if (task != (tcb_record *)0) {
        retire_tcb_record(task);
        g_character_audio_stop_check_task_00470670 = (tcb_record *)0;
    }
}

/* Target 0x00219A40. Register the ADX stop-check callback TCB and retain its
 * pointer in the shared task slot. */
void register_character_audio_stop_check_task(void);


/* Target 0x00218880. For each of the five request records, query the route
 * only when its selector is valid and its transition is complete. When the
 * route reports an idle/finished ADXT state (0 or 5), release it and clear
 * the request fields. */
void clear_completed_character_audio_requests(void);



/* Target 0x002194C0. Validate the category/selection pair, request its
 * resource on the chosen route, and publish the observed transition fields. */
void configure_character_audio_resource_request(
    CharacterAudioResourceRequestRecord *record,
    int32_t category, int32_t selection, int32_t route_index);


/* Target 0x00219410. Start the selected request, then advance state 1 or 2
 * to state 3 while turning its associated audio route off. */
void begin_character_audio_resource_transition(
    CharacterAudioResourceRequestRecord *record,
    int32_t category, int32_t selection, int32_t route_index)
{
    configure_character_audio_resource_request(
        record, category, selection, route_index);

    if (record->transition_state_0c == 2) {
        goto transition_body;
    }
    if (record->transition_state_0c != 1) {
        return;
    }
    asm {
        nop
    }
transition_body:
    set_audio_route_state(record->resource_state_08, 0);
    record->transition_state_0c = 3;
    asm {
        nop
    }
}

/* Target 0x00219470. Advance an already-configured request from state 1 or
 * state 2 to state 3 and turn its associated audio route off. */
void advance_character_audio_resource_transition(
    CharacterAudioResourceRequestRecord *record)
{
    if ((record->transition_state_0c == 2) ||
        (record->transition_state_0c == 1)) {
        set_audio_route_state(record->resource_state_08, 0);
        record->transition_state_0c = 3;
        asm {
            nop
        }
    }
}

/* Target 0x001D9D20. Resolve the current animation selection, then dispatch
 * the signed event value through the three observed resource-action ranges. */
void dispatch_character_animation_resource_event(
    void *character_state, int32_t event_value);


/* Target 0x001D9EB0. Resolve the random-action encodings used by animation
 * events, reset the old action/track state, then start the selected action. */
void dispatch_character_animation_action(void *character_state,
                                         int32_t action_id);

