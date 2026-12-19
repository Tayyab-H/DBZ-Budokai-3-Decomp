#include "m2c_prelude.h"
typedef struct PairNode PairNode;
struct PairNode {
    u8 pad[0x20];
    f32 radius;
    s32 unk24;
    s32 (*callback)(s32, s32, s64);
    s32 context;
    u8 pad30[5];
    s8 group;
    s16 priority;
    s32 flags;
    PairNode *next;
};
PairNode *FUN_001ea230(void);
f32 squared_distance_between_xyz_points(PairNode *, PairNode *);
s32 update_character_pair_blend_state(PairNode *, PairNode *);
void FUN_001c3e10(void)
{
    PairNode *a;
    PairNode *b;
    s16 pa, pb;
    s32 hit;
    s32 event;
    s64 value;
    f32 radius;
    f32 distance;
    a = FUN_001ea230();
    if (a) {
        do {
            if (!(a->flags & 2) && !(a->flags & 0x40)) {
                b = a->next;
                if (b) {
                    do {
                        if (!(b->flags & 2) && !(b->flags & 0x40) && a->group != b->group) {
                            distance = squared_distance_between_xyz_points(a, b);
                            radius = a->radius + b->radius;
                            if (distance < radius * radius) {
                                pa = a->priority;
                                pb = b->priority;
                                hit = update_character_pair_blend_state(a, b);
                                if (a->callback) {
                                    event = 1;
                                    value = pb;
                                    if (hit) {
                                        value = a->context;
                                        event = 5;
                                    } else if (value < pa) {
                                        event = 2;
                                    } else if (pa < value) {
                                        event = 3;
                                    }
                                    if (a->callback(a->context, event, value))
                                        a->flags |= 2;
                                }
                                if (b->callback) {
                                    event = 1;
                                    value = pa;
                                    if (hit) {
                                        value = b->context;
                                        event = 5;
                                    } else if (value < pb) {
                                        event = 2;
                                    } else if (pb < value) {
                                        event = 3;
                                    }
                                    if (b->callback(b->context, event, value))
                                        b->flags |= 2;
                                }
                            }
                        }
                        b = b->next;
                    } while (b);
                }
            }
            a = a->next;
        } while (a);
    }
}
