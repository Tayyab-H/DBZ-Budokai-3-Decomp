#include "m2c_prelude.h"
#include "shot_resource_handlers.h"
#include "vector_math.h"

void FUN_0020c600(ShotResourceMessage *);
void FUN_0020bf30(ShotResourceMessage *);

void prepare_shot_resource_message(ShotResourceMessage *message)
{
    const u8 *reverse_context_position;
    switch (message->operation_52) {
    case 0:
    case 5:
    case 6:
    case 7:
        FUN_0020c600(message);
        FUN_0020bf30(message);
        break;
    case 1:
    case 8:
        FUN_0020c600(message);
        FUN_0020bf30(message);
        switch (message->direction_mode_58) {
        case 0:
            break;
        case 1:
            normalize_vector3_in_place(message->direction_30.lane);
            break;
        case 2: {
            const u8 *context = (const u8 *)message->render_context;
            const u8 *context_position = context + 0x650;
            float *destination = message->direction_30.lane;
            const u8 *owner = *(const u8 *const *)(context + 0x1354);
            const u8 *owner_position = owner + 0x650;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(owner_position)
                lqc2 vf2, 0(context_position)
                vsub.xyz vf1, vf1, vf2
                sqc2 vf1, 0(destination)
            }
            normalize_vector3_in_place(message->direction_30.lane);
            break;
        }
        case 3: {
            const u8 *owner_context = (const u8 *)message->render_context;
            float *destination = message->direction_30.lane;
            const u8 *owner = *(const u8 *const *)(owner_context + 0x1354);
            const u8 *owner_position = owner + 0x650;
            reverse_context_position = (const u8 *)message->render_context + 0x650;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(reverse_context_position)
                lqc2 vf2, 0(owner_position)
                vsub.xyz vf1, vf1, vf2
                sqc2 vf1, 0(destination)
            }
            normalize_vector3_in_place(message->direction_30.lane);
            break;
        }
        case 4: {
            const u8 *owner_context = (const u8 *)message->render_context;
            const u8 *context = (const u8 *)message->render_context;
            float *destination = message->direction_30.lane;
            const u8 *owner = *(const u8 *const *)(owner_context + 0x1354);
            const u8 *context_position = context + 0x650;
            const u8 *owner_position = owner + 0x650;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(owner_position)
                lqc2 vf2, 0(context_position)
                vsub.xyz vf1, vf1, vf2
                sqc2 vf1, 0(destination)
            }
            normalize_vector3_in_place(message->direction_30.lane);
            break;
        }
        case 5:
            break;
        }
        break;
    case 2:
    case 9: {
        const float *source;
        FUN_0020bf30(message);
        if (message->mode_54 >= 6 && message->mode_54 != 11)
            message->flags_74 |= 0x40U;
        source = message->source_vector.lane;
        message->flags_74 |= 1U;
        /* VU0 macro code */
        asm volatile {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(message)
        }
        break;
    }
    case 3:
        break;
    case 4:
    case 10:
        FUN_0020c600(message);
        break;
    }
}
