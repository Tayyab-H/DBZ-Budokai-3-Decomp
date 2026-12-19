#include "common.h"

typedef struct AnimationEvent {
    u8 unknown00[8];
    u16 flags;
} AnimationEvent;

typedef struct AnimationEventNode AnimationEventNode;
struct AnimationEventNode {
    u8 unknown00[0x20];
    const AnimationEvent *event;
    u8 unknown24[8];
    AnimationEventNode *next;
};

AnimationEventNode *find_character_animation_event_node_by_flags(
    AnimationEventNode *node, u32 required_flags)
{
    while ((((u32)node > 0u) ^ 1u) == 0u && (node->event->flags & required_flags) == 0u) {
        node = node->next;
    }
    return node;
}
