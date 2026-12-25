#include "m2c_prelude.h"
#include <stddef.h>

typedef struct {
    u8 pad0[0xB9C];
    s32 animation;
    u32 padBA0;
    s32 variant;
    u8 padBA8[0x7A8];
    s32 side;
    u8 pad1354[0x9A8];
    s32 condition;
} ShotActor;

typedef struct {
    u8 pad0[0x14];
    s32 resource;
    u32 pad18;
    s32 latched_resource;
} ShotBankCursor;

typedef struct {
    u8 header[0x10];
    ShotBankCursor resource;
    u8 pad30[0x450];
} ShotBank;

typedef struct {
    ShotBank banks[2];
    u8 pad900[0x10];
    u32 runtime_value;
    s16 driver_enabled;
    s16 pad916;
    s16 focus_enabled;
} ShotBanks;

typedef struct {
    u8 head[0x50];
    s16 flags, selector, count, mode, extra;
    u8 pad5A[0x12];
    ShotActor *actor;
    u8 pad70[8];
    s32 option, limit;
    u8 pad80[0x14];
    s16 x, y, z;
    u8 pad9A[6];
    s16 mode_a, mode_b, mode_c;
    u8 padA6[10];
} __attribute__((aligned(16))) ShotMessage;

typedef struct {
    u8 head[0x10];
    s32 side, variant;
    u8 tail[0x18];
} __attribute__((aligned(16))) S48;

typedef struct {
    u8 head[0xC];
    s32 enabled, side;
    u8 tail[0x18];
} ModeRequest;

typedef struct {
    u8 head[0x10];
    ShotActor *actor;
    s16 type, index;
    u8 tail[8];
} __attribute__((aligned(16))) ResourceRequest;

typedef struct {
    u8 head[0x10];
    ShotActor *actor;
    u32 pad14;
    u32 selector;
    u32 pad1C;
    u32 param0, param1;
    s16 lookup, resource;
    s16 flags, effect;
} AtrTrackRequest;

typedef char CheckActor[(offsetof(ShotActor, side)==0x1350 && offsetof(ShotActor, condition)==0x1CFC)?1:-1];
typedef char CheckBank[(sizeof(ShotBank)==0x480 && offsetof(ShotBanks,focus_enabled)==0x918)?1:-1];
typedef char CheckPacket[(sizeof(ShotMessage)==0xB0 && offsetof(ShotMessage, selector)==0x52 && sizeof(ModeRequest)==0x2C && sizeof(AtrTrackRequest)==0x30 && sizeof(S48)==0x30 && sizeof(ResourceRequest)==0x20)?1:-1];

extern ShotBanks *D_0046FE4C;
extern const s32 D_00451B20[];
extern void *memset_001258f8(void *, s32, u32);
extern void FUN_00243de0(s32, S48 *);
extern void FUN_00218440(s32, ModeRequest *);
extern void FUN_0025bd40(u8 *);
extern void FUN_00244410(u8 *, s32);
extern void FUN_00215990(s64);
extern void FUN_002c6d40(u8 *, s32, s32);
extern void prepare_shot_resource_message(void *);
extern void dispatch_character_shot_resource_operation(s32, void *);
extern void or_shared_state_mask_group_b(s32);
extern void or_shared_state_mask_group_a(s32);
extern void process_atr_track_records(const AtrTrackRequest *);

static inline void prepare_message_and_dispatch(ShotMessage *message)
{
    prepare_shot_resource_message(message);
    dispatch_character_shot_resource_operation(message->selector, message);
}

void FUN_00245da0(s32 event, u8 **parameters)
{
    S48 animation;
    ShotMessage message;
    ModeRequest request;
    AtrTrackRequest atr;
    ResourceRequest new_effect;
    ShotActor *actor = (ShotActor *)*parameters;
    ShotBanks *banks = D_0046FE4C;
    s32 side = actor->side;
    ShotBankCursor *cursor = &banks->banks[side].resource;
    s32 resource, condition, variant;

    switch (event) {
    case 300:
        animation.side = side;
        animation.variant = 0;
        FUN_00243de0(2, &animation);
        break;

    case 301:
        memset_001258f8(&message, 0, sizeof(message));
        message.extra = 0;
        message.flags = 2;
        message.count = 1;
        message.actor = actor;
        message.limit = 20;
        if (actor->animation == 0x68) {
            message.selector = 3;
            message.mode_a = 2;
            message.mode_b = 9;
            message.mode_c = 3;
            message.option = 20;
            message.x = 1;
            message.z = 1;
            message.y = 0;
            message.mode = 0;
            prepare_message_and_dispatch(&message);
        } else {
            message.selector = 0;
            message.x = 7;
            message.y = 7;
            message.mode = 8;
            message.mode_b = 0x17;
            message.mode_a = 0;
            message.option = 3;
            prepare_message_and_dispatch(&message);
            message.option = 2;
            prepare_message_and_dispatch(&message);
        }
        break;

    case 302:
        memset_001258f8(&message, 0, sizeof(message));
        message.extra = 0;
        message.flags = 2;
        message.count = 1;
        message.actor = actor;
        message.limit = 20;
        if (actor->animation == 0x68) {
            message.selector = 3;
            message.mode_a = 2;
            message.mode_b = 9;
            message.mode_c = 3;
            message.option = 20;
            message.x = 1;
            message.z = 1;
            message.y = 0;
            message.mode = 0;
            prepare_message_and_dispatch(&message);
        } else {
            message.selector = 0;
            message.x = 7;
            message.y = 7;
            message.mode = 8;
            message.mode_b = 0x17;
            message.mode_a = 0;
            message.option = 0;
            prepare_message_and_dispatch(&message);
            message.option = 0x12;
            prepare_message_and_dispatch(&message);
        }
        break;

    case 303:
        memset_001258f8(&message, 0, sizeof(message));
        message.extra = 0;
        message.flags = 2;
        message.count = 1;
        message.actor = actor;
        message.limit = 20;
        if (actor->animation == 0x68) {
            message.selector = 3;
            message.mode_a = 2;
            message.mode_b = 9;
            message.mode_c = 3;
            message.x = 1;
            message.z = 1;
            message.y = 0;
            message.mode = 0;
            message.option = 20;
            prepare_message_and_dispatch(&message);
        } else {
            message.selector = 0;
            message.x = 7;
            message.y = 7;
            message.mode = 8;
            message.mode_b = 0x17;
            message.mode_a = 0;
            message.option = 6;
            prepare_message_and_dispatch(&message);
            message.option = 7;
            prepare_message_and_dispatch(&message);
        }
        break;

    case 304:
        if (cursor->latched_resource == -1) {
            cursor->latched_resource = cursor->resource;
            memset_001258f8(&message, 0, sizeof(message));
            message.flags = 0x400;
            message.selector = 10;
            message.mode_c = 10;
            message.count = 1;
            message.x = 5;
            message.mode_b = 16;
            message.option = 1;
            message.y = 5;
            message.z = 5;
            message.mode_a = 0;
            message.actor = actor;
            prepare_message_and_dispatch(&message);
            memset_001258f8(&new_effect, 0, sizeof(new_effect));
            new_effect.type = 4;
            new_effect.actor = actor;
            new_effect.index = 14;
            FUN_0025bd40((u8 *)&new_effect);
        }
        break;
    case 305:
        request.enabled = 1;
        request.side = actor->side;
        FUN_00218440(16, &request);
        break;
    case 306:
        or_shared_state_mask_group_b(-1);
        break;
    case 307:
        return;
    case 308:
        memset_001258f8(&atr, 0, sizeof(atr));
        atr.effect = 2;
        atr.lookup = 7;
        atr.selector = 0;
        atr.actor = actor;
        atr.flags |= -0x4000;
        condition = actor->condition;
        resource = D_00451B20[condition];
        if (condition == 0x1B) {
            variant = actor->variant;
            if (variant == 1 || variant == 2)
                resource = 0x23;
            if (variant == 5)
                resource = 0;
        } else if (condition == 0x26) {
            variant = actor->variant;
            if (variant == 1)
                resource = 0x23;
            if (variant == 2)
                resource = 0;
        }
        atr.resource = (s16)resource;
        atr.param0 = (u32)actor->variant * 2 + 25;
        atr.param1 = (u32)actor->variant * 2 + 25;
        process_atr_track_records(&atr);
        FUN_00244410((u8 *)actor, atr.resource);
        break;
    case 309:
        or_shared_state_mask_group_b(side);
        break;
    case 310:
        or_shared_state_mask_group_a(side);
        break;
    case 311:
        banks->driver_enabled = 1;
        break;
    case 312:
        banks->driver_enabled = 0;
        D_0046FE4C->runtime_value = 0;
        break;
    case 313:
        FUN_00215990(-1);
        break;
    case 314:
        banks->focus_enabled = 1;
        break;
    case 316:
        animation.side = side;
        FUN_00243de0(5, &animation);
        break;
    case 317:
        if (actor->animation == 0x25)
            FUN_002c6d40((u8 *)actor, 2, 9);
        break;
    }
}
