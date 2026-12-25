#include "m2c_prelude.h"

typedef struct Tcb Tcb;
typedef void (*TcbCallback)(Tcb *);
struct Tcb { u8 pad00[0x1C]; TcbCallback callback; };
typedef struct RenderNode RenderNode;
typedef union CommandQuad { u128 quad; s32 word[4]; } CommandQuad;
typedef struct LifecycleCommand { s8 slot; u8 mode; s16 resource, parameter, next; } LifecycleCommand;
typedef struct CommandList { LifecycleCommand entry[3]; } CommandList;

extern u8 *D_00470910;
extern const CommandQuad D_00455E40;
extern const CommandList D_00455FD0;
extern s32 D_005116E8[], D_00511768[];
extern const char D_0046EDA0[];
extern s32 FUN_0022bf80(RenderNode *);
extern void collect_render_node_graph(RenderNode *, s32);
extern void retire_tcb_record(Tcb *);
extern void FUN_0028ee90(void *, void *, void *, void *, const void *, s32, s32, s32);
extern void FUN_0028eb90(void *, f32, f32);
extern Tcb *register_tcb(TcbCallback, TcbCallback, u32, u32, u32, const char *);
extern void FUN_002bc250(Tcb *);
extern void FUN_002bac80(Tcb *);
extern void FUN_002bb890(Tcb *);
extern void FUN_002bb650(Tcb *);

#define NODE_AT(off) (*(RenderNode **)(D_00470910 + (off)))
#define TASK_AT(off) (*(Tcb **)(D_00470910 + (off)))
#define COUNT_AT(p, off) (*(s32 *)((p) + (off)))

static inline void discard_node(s32 offset)
{
    RenderNode *node = NODE_AT(offset);
    if (node != 0) {
        collect_render_node_graph(node, 1);
        NODE_AT(offset) = 0;
    }
}

static inline void discard_task(s32 offset)
{
    Tcb *task = TASK_AT(offset);
    if (task != 0) {
        retire_tcb_record(task);
        TASK_AT(offset) = 0;
    }
}

static inline void load_commands(const void *command)
{
    u8 *state = D_00470910;
    FUN_0028ee90(state + 0x38, state + 0x14C, state + 0x158, state + 0x168, command,
        COUNT_AT(state, 0x274), COUNT_AT(state, 0x278), 0x600000);
}

void FUN_002bba30(Tcb *task)
{
    CommandQuad first;
    CommandList second;
    TcbCallback callback;

    if (FUN_0022bf80(NODE_AT(0x1C0)) != 0xFF)
        return;
    discard_node(0x1C0);
    discard_task(0xA8);
    if (COUNT_AT(D_00470910, 0x40C) != 0) {
        callback = FUN_002bc250;
        task->callback = callback == 0 ? 0 : callback;
        return;
    }
    first = D_00455E40;
    load_commands(&first);
    {
        u8 *state = D_00470910;
        FUN_0028eb90(*(void **)(state + 0x44), (f32)COUNT_AT(state, 0x298), 0.0f);
    }
    discard_node(0x1C8);
    discard_task(0x94);
    discard_node(0x1BC);
    discard_task(0x9C);
    discard_node(0x1B8);
    discard_task(0x90);
    if (D_00511768[0] != 0) {
        u8 *state;
        Tcb *next;
        second = D_00455FD0;
        load_commands(&second);
        FUN_0028eb90(*(void **)(D_00470910 + 0xC8), (f32)D_005116E8[0], 0.0f);
        state = D_00470910;
        TASK_AT(0x148) = register_tcb(FUN_002bac80, 0, (u32)COUNT_AT(state, 0x274) + 0x44, 2,
            (u32)COUNT_AT(state, 0x278), D_0046EDA0);
        if (FUN_002bb890 == 0) callback = 0; else callback = FUN_002bb890; task->callback = callback;
    } else {
        callback = FUN_002bb650;
        task->callback = callback == 0 ? 0 : callback;
    }
}
