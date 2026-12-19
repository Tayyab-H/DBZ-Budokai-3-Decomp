#include "animation_event_registry.h"

#include <string.h>

/* Target 0x00219D80. Consume one active subscription slot, enqueue the
 * record in the 16-entry reuse ring, unlink it from the doubly linked list,
 * and clear both links. The count decrement precedes link validation, as in
 * the target control flow. */
void unlink_and_recycle_animation_event_subscription(
    AnimationEventSubscriptionRecord *record);


/* Target 0x00219EA0. Walk the active list and retire entries whose type mask
 * and event-flag words satisfy one of the four observed filter modes. Save
 * the successor before unlinking because the recycle helper clears both
 * links. A zero subscription mask selects all types. */
void remove_animation_event_subscriptions_matching_masks(
    uint32_t subscription_mask, uint32_t event_flags, int32_t match_mode);


/* Target 0x0021A030. Consume the next preallocated record while fewer than
 * sixteen subscriptions are active, append it to the active list, then copy
 * the selector and three registration words into the record. */
void allocate_animation_event_subscription(
    const uint16_t *selector, uint32_t registration_value,
    uint32_t filter_mask, uint32_t filter_value);


/* Target 0x0021A120. Clear the sentinel records, record pool and reuse ring,
 * initialize the two-ended active-list sentinels, and seed the free ring
 * with the sixteen fixed record addresses. */
void *initialize_animation_event_subscription_registry(void);


/* Target 0x00219CF0, dispatch-table entry 0. For matching subscription
 * registrations, report the largest selector-value and selector-flag bytes. */
void find_animation_event_subscription_selector_maxima(
    AnimationEventQueryResult *result, int32_t registration_key);


/* Target 0x00219C70, dispatch-table entry 1. Select the smallest 16-bit
 * selector identifier among matching registrations and copy its two value
 * bytes into the query result. */
void find_minimum_animation_event_subscription_selector(
    AnimationEventQueryResult *result, int32_t registration_key);


/* Target 0x00219BC0, dispatch-table entry 2. Average the selector-value byte
 * over the active count for matching registrations, saturate to 255, and
 * reduce the selector-flag bytes to a boolean OR result. */
void average_animation_event_subscription_selectors(
    AnimationEventQueryResult *result, int32_t registration_key);


/* Target 0x00219E70. Initialize the 4-byte result and tail-dispatch through
 * the original three-entry table, whose first entry is the selector maxima
 * routine at 0x00219CF0. */
void dispatch_animation_event_selector_query(
    AnimationEventQueryResult *result, int32_t registration_key,
    int32_t query_mode)
{
    result->selector_id_00 = 0xffffu;
    result->selector_value_02 = 0;
    result->selector_flag_03 = 0;
    g_animation_event_subscription_query_dispatch_table_0044f6c8[query_mode](
        result, registration_key);
}
