#include "m2c_prelude.h"

typedef struct EventSubscription EventSubscription;
struct EventSubscription {
    u8 pad[2];
    u8 primary, secondary;
    s32 selector;
    u8 gap[0x14];
    EventSubscription *next;
};
extern EventSubscription *D_0058A8FC[];
extern EventSubscription D_0058A900[];

void find_animation_event_subscription_selector_maxima(u8 *output, s32 selector)
{
    EventSubscription *subscription = D_0058A8FC[0];
    s32 primary_max = 0;
    s32 secondary_max = 0;
    if (subscription != &D_0058A900[0]) {
        do {
            s32 node_selector;
            if (selector == -1 ||
                ((node_selector = subscription->selector), node_selector == selector) ||
                node_selector == -1) {
                u8 primary = subscription->primary;
                u8 secondary;
                if ((primary_max & 0xFF) < primary)
                    primary_max = primary;
                secondary = subscription->secondary;
                if ((secondary_max & 0xFF) < secondary)
                    secondary_max = secondary;
            }
            subscription = subscription->next;
        } while (subscription != &D_0058A900[0]);
    }
    output[2] = (u8)primary_max;
    output[3] = (u8)secondary_max;
}
