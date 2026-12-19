#include "m2c_prelude.h"
typedef struct { u8 pad[0xCAE]; s16 state; } Actor;
typedef struct { Actor *owner; u8 pad04[8]; s32 mode; u8 pad10[0x10]; s32 stage; u8 pad24[0x1C]; } HyperState;
extern HyperState *D_0047091C;
extern u32 D_004565B0[34];
extern s32 advance_hyper_render_callback_state(void *);
/* The basic transition is shared by hyper modes 17, 19, and 21. */
static inline s32 update_basic_hyper_stage(Actor *actor)
{
    HyperState *state = D_0047091C;
    s32 stage = state->stage;
    s32 result = 0;
    switch (stage) {
    case 0:
        if (state->owner == actor) {
            result = 5;
            state->stage = state->stage + 1;
        }
        break;
    case 1:
        if (state->owner == actor && actor->state == 5)
            state->stage = state->stage + 1;
        break;
    }
    return result;
}
s32 select_hyper_render_callback(Actor *actor)
{
    s32 result = -3;
    u32 flags;
    HyperState *hyper = D_0047091C;
    if (hyper != 0 && hyper->mode >= 0 && hyper->mode < 34)
        flags = D_004565B0[hyper->mode];
    else
        flags = 0;
    if (flags & 1) result = 0;
    if (flags & 4) result = 1;
    if (flags & 0x20) result = 11;
    if (flags & 0x40) result = 9;
    /* Mode-4 scene startup binds the context before actor callbacks run. */
    switch (hyper->mode) {
    case 17:
        result = update_basic_hyper_stage(actor);
        break;
    case 19:
        result = update_basic_hyper_stage(actor);
        break;
    case 21:
        result = update_basic_hyper_stage(actor);
        break;
    case 33:
        result = advance_hyper_render_callback_state(actor);
        break;
    }
    return result;
}
