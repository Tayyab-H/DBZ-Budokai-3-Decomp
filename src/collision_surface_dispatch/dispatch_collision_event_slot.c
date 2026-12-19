#include "collision_surface_dispatch.h"
#include <stdint.h>
#include <string.h>

typedef void (*CollisionEventHandler)(int32_t, CollisionSurfaceEvent *, void *, uint32_t);
typedef struct { CollisionEventHandler slots[14]; } CollisionEventTable;
extern CollisionEventTable D_0044B750;
extern uint32_t D_0051CD0C[4];
extern uint32_t FUN_001ffba0(float, float);
extern uint32_t FUN_001a50f0(uint32_t, uint32_t);
extern uint32_t FUN_00209540(uint32_t, uint32_t, uint32_t);
extern void FUN_00209b50(uint32_t, CollisionSurfaceEvent *, uint32_t);

void dispatch_collision_event_slot(int32_t scene_index, int32_t event_slot, CollisionSurfaceEvent *event, void *event_payload, uint32_t flags, uint32_t inherited_s4)
{
    uint32_t resource_record;
    if (flags == 0)
        flags |= FUN_001ffba0(event->context_position[0], event->context_position[2]);
    if (event_slot < 14) {
        CollisionEventTable table = D_0044B750;
        CollisionEventHandler handler = table.slots[event_slot];
        if (handler)
            handler(scene_index, event, event_payload, flags);
    } else {
        uint32_t resource = FUN_001a50f0(D_0051CD0C[0], event_slot);
        if (resource)
            resource_record = FUN_00209540(resource, 0x02000001, 0);
        if (resource_record)
            FUN_00209b50(resource_record, event, 0);
    }
}
