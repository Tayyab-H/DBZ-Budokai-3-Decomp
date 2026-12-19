#include "m2c_prelude.h"

typedef struct Node Node;
typedef void (*MenuHook)(void);
typedef struct tcb_record tcb_record;
typedef void (*TaskHook)(tcb_record *);
typedef struct { u8 prefix[0x1C]; TaskHook callback; } MenuTask;
extern void *D_00470934;
extern s8 D_004703F4;
void set_render_record_value(Node *, s32, f32);
void FUN_002ddd40(void), FUN_002d9f80(void), FUN_002db600(void);
void FUN_002dfdf0(tcb_record *);
void FUN_002d9930(void), FUN_002d9580(void), FUN_002d44c0(void);

#define RESET(offset) set_render_record_value(*(Node **)(menu + (offset)), 1, 0.0f)
#define HOOK(offset) (*(MenuHook *)(menu + (offset)))

void FUN_002ddd40(void)
{
    u8 *menu = D_00470934;
    if (*(f32 *)(menu + 0x388) < 75.0f) {
        f32 step = D_004703F4 != 3 ? 1.0f : 1.2f;
        *(f32 *)(menu + 0x388) += step;
        HOOK(0x344) = FUN_002ddd40;
    } else {
        s32 i;
        u8 *entry;
        MenuTask *task;
        MenuHook first = FUN_002d9f80;
        MenuHook second = FUN_002db600;
        TaskHook draw;
        *(f32 *)(menu + 0x388) = 0.0f;
        HOOK(0x34C) = first;
        HOOK(0x344) = second;
        task = *(MenuTask **)(menu + 0x320);
        draw = FUN_002dfdf0;
        if (&FUN_002dfdf0 == 0) draw = 0;
        else draw = FUN_002dfdf0;
        task->callback = draw;
        RESET(0x10);
        RESET(0x34);
        RESET(0x14);
        for (i = 0, entry = menu; i < 6; ++i, entry += 4)
            set_render_record_value(*(Node **)(entry + 0x18), 1, 0.0f);
        *(f32 *)(menu + 0x3A4) = 0.0f;
        *(f32 *)(menu + 0x38C) = 0.0f;
        HOOK(0x354) = FUN_002d9930;
        *(s32 *)(menu + 0x394) = 0;
        HOOK(0x35C) = FUN_002d9580;
        *(s32 *)(menu + 0x398) = 0;
        HOOK(0x360) = FUN_002d44c0;
        RESET(0x28C);
        RESET(0x290);
        RESET(0x294);
        RESET(0x298);
        RESET(0x29C);
        RESET(0x2A0);
    }
}
