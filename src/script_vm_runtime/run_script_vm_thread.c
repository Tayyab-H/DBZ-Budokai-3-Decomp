typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ScriptContext {
    u32 reg[16];
} ScriptContext;

typedef struct ScriptThread ScriptThread;
typedef struct ScriptRecord ScriptRecord;

typedef s32 (*OpcodeHandler)(ScriptThread *thread, ScriptContext *ctx, u8 **pc);
typedef s32 (*SecondaryHandler)(ScriptThread *thread, ScriptContext *ctx);
typedef s32 (*ThreadHook)(ScriptThread *thread, ScriptContext *ctx);

typedef struct ScriptSlot {
    u8 pad00[0xC];
    u32 active;                                   /* +0x0C */
    u8 pad10[0x4];
    u32 retire_mask;                              /* +0x14 */
    u32 retire_value;                             /* +0x18 */
    u8 pad1C[0x24];
    u32 row_bytes;                                /* +0x40 */
    SecondaryHandler **pages;                     /* +0x44 */
    u8 pad48[0x8];
    void (*on_child)(ScriptThread *child, ScriptContext *ctx); /* +0x50 */
} ScriptSlot;

struct ScriptThread {
    ScriptSlot *slot;                             /* +0x00 */
    ScriptContext *ctx;                           /* +0x04 */
    s16 countdown;                                /* +0x08 */
    s16 index;                                    /* +0x0A */
    ThreadHook enter;                             /* +0x0C */
    ThreadHook status;                            /* +0x10 */
    ThreadHook leave;                             /* +0x14 */
};

struct ScriptRecord {
    u8 pad[0x30];
    ScriptThread thread;
};

extern OpcodeHandler *D_00400AD0[];

void retire_tcb_record(void *record);
void retire_tcb_records_by_masks(u32 mask, u32 value, s32 mode);
ScriptRecord *create_script_vm_thread(ScriptSlot *slot, u32 entry_pc, u32 priority_addend);

void run_script_vm_thread(ScriptRecord *record)
{
    ScriptThread *thread;
    ScriptContext *ctx;
    u8 *pc;
    s32 result;
    OpcodeHandler handler;
    SecondaryHandler secondary;
    ThreadHook hook;
    u32 mask;
    ScriptRecord *child;
    void (*on_child)(ScriptThread *, ScriptContext *);

    thread = &record->thread;
    ctx = record->thread.ctx;
    pc = (u8 *)ctx->reg[9];

    if (record->thread.enter != 0)
    {
        hook = thread->enter;
        hook(thread, ctx);
    }

    if (thread->status != 0) {
        hook = thread->status;
        result = hook(thread, ctx);
        if ((u8)result != 1)
            goto dispatch;
    }

    if (thread->slot->active == 3)
        goto done;

    result = thread->countdown;
    if (result > 0) {
        thread->countdown = --result;
        goto done;
    }

run:
    do {
        result = *pc++;
        handler = D_00400AD0[result >> 4][result & 0xF];
        result = handler(thread, ctx, &pc);
    } while (result == 1);

dispatch:
    switch ((u8)result) {
    case 2:
        thread->countdown = result >> 8;
        ctx->reg[11] = ctx->reg[15] + thread->slot->row_bytes;
        ctx->reg[9] = ctx->reg[10];
        break;
    case 3:
        thread->countdown = result >> 8;
        ctx->reg[9] = (u32)pc;
        break;
    case 4:
        retire_tcb_record(record);
        break;
    case 5:
        thread->slot->active = 4;
        mask = thread->slot->retire_mask;
        retire_tcb_records_by_masks(mask, thread->slot->retire_value, 1);
        thread->slot->active = 2;
        child = create_script_vm_thread(thread->slot, ctx->reg[0], ctx->reg[1]);
        on_child = thread->slot->on_child;
        if (on_child != 0)
            on_child(&child->thread, ctx);
        return;
    case 6:
        mask = thread->slot->retire_mask;
        retire_tcb_records_by_masks(mask, thread->slot->retire_value, 1);
        break;
    case 7:
        ctx->reg[9] = (u32)pc;
        secondary = thread->slot->pages[(result >> 12) & 0xFFF][(result >> 8) & 0xF];
        result = secondary(thread, ctx);
        if (result == 1)
            goto run;
        goto dispatch;
    case 8:
        return;
    case 0:
    case 1:
    default:
        break;
    }

done:
    if (thread->leave != 0)
    {
        hook = thread->leave;
        hook(thread, ctx);
    }
}
