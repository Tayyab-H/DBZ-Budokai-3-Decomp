#include "m2c_prelude.h"

typedef struct AnimEventActor AnimEventActor;
struct AnimEventActor {
    u8 before_event_code[0xCAC];
    s16 event_code;
    u8 before_partner[0x1354 - 0xCAE];
    AnimEventActor *partner;
};
typedef struct {
    AnimEventActor *volatile primary;
    u8 before_codes[0x32 - 4];
    s16 primary_event, partner_event;
    u8 event5, event2, event3, event4, event6, event7, event8;
} AnimEventContext;

extern AnimEventContext *D_0047091C;

void record_character_animation_status_event(s32 selector, void *character)
{
    AnimEventContext *ctx = D_0047091C;
    AnimEventActor *actor = character;
    AnimEventActor *primary;

    if (ctx == 0) return;
    switch (selector) {
    case 0:
        ctx->primary_event = -1;
        ctx->partner_event = -1;
        ctx->event2 = 0;
        ctx->event3 = 0;
        ctx->event4 = 0;
        ctx->event6 = 0;
        ctx->event7 = 0;
        ctx->event8 = 0;
        break;
    case 1:
        primary = ctx->primary;
        if (primary == actor) {
            ctx->primary_event = actor->event_code;
        } else if (primary->partner == actor) {
            ctx->partner_event = actor->event_code;
        }
        break;
    case 2: if (ctx->primary == actor) ctx->event2 = 1; break;
    case 3: if (ctx->primary == actor) ctx->event3 = 1; break;
    case 4: if (ctx->primary == actor) ctx->event4 = 1;
        /* fall through */
    case 5: if (ctx->primary == actor) ctx->event5 = 1; break;
    case 6: if (ctx->primary == actor) ctx->event6 = 1; break;
    case 7: if (ctx->primary == actor) ctx->event7 = 1; break;
    case 8: if (ctx->primary == actor) ctx->event8 = 1; break;
    }
}
