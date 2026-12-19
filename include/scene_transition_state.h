#ifndef DBZ3_SCENE_TRANSITION_STATE_H
#define DBZ3_SCENE_TRANSITION_STATE_H

#include <stdint.h>

typedef struct SceneTransitionOverlayState {
    uint32_t opaque_00;
    const void *resource_header;       /* +0x04 */
    uint32_t state_word_08;
    float transition_progress;         /* +0x0C */
    float elapsed_time;                /* +0x10 */
    int8_t vertical_selection;         /* +0x14 */
    int8_t overlay_level;               /* +0x15 */
    uint8_t opaque_16[2];
    struct tcb_record *tcb_record_18;   /* retired by this transition path */
} SceneTransitionOverlayState;

/* The global contains a pointer to the active transition state. */
extern volatile SceneTransitionOverlayState * volatile
    g_scene_transition_overlay_state;   /* pointer slot at 0x00470938 */

typedef void (*SceneTransitionTaskCallback)(void *task_context);

typedef struct SceneTransitionTaskCallbackSlot {
    uint8_t opaque_00[0x1C];
    SceneTransitionTaskCallback callback; /* +0x1C */
} SceneTransitionTaskCallbackSlot;

#endif
