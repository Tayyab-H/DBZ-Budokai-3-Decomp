#include "m2c_prelude.h"

typedef struct {
    u8 pad00[0x10];
    s16 kind;
} TaskCommand;

typedef struct {
    u8 pad00[0x1C];
    s16 index;
    u8 pad1e[0x2];
    u8 body[0xC];
    TaskCommand *command;
} Task;

typedef struct {
    u8 pad00[0x18];
    s32 pending;
} TaskSlot;

typedef struct {
    u8 pad0000[0x88EC];
    s32 locked;
    u8 pad88f0[0x2C];
    f32 timer;
    u8 pad8920[0x24];
    s16 busy;
    u8 pad8946[0x16C];
    s8 enabled;
    s8 side;
} BattleState;

extern s32 (*D_00450210[])(u8 *);
extern u8 *D_0046FE4C;
extern BattleState *D_00470570;
void FUN_002152e0(Task *);

static inline s32 current_side(BattleState *battle)
{
    return (battle->enabled != 0 && battle->timer > 0.0f) ? battle->side : -1;
}

static inline s32 battle_idle(BattleState *battle)
{
    return !(battle->busy != 0);
}

static inline s32 is_turn(BattleState *battle, s32 index)
{
    s32 turn = 0;
    if (index == current_side(battle)) {
        if (battle_idle(battle))
            turn = 1;
    }
    return turn;
}

static inline s32 slot_active(s32 index)
{
    BattleState *battle = D_00470570;
    s32 active;
    if (battle != 0) {
        active = 1;
        if (battle->locked == 0) {
            if (!is_turn(battle, index))
                active = 0;
        }
        return active;
    }
    return 0;
}

void FUN_00252440(Task *task)
{
    u8 *body = task->body;
    TaskSlot *slot = (TaskSlot *)(D_0046FE4C + task->index * 0x480 + 0x10);
    s32 (*handler)(u8 *) = D_00450210[task->command->kind];

    if (slot_active(task->index))
        return;
    if (slot->pending != 0) {
        FUN_002152e0(task);
        slot->pending = 0;
        return;
    }
    if (handler(body)) {
        FUN_002152e0(task);
        return;
    }
}
