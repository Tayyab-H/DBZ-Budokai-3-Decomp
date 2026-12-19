#include "m2c_prelude.h"
typedef struct { s16 kind,stage; } Entry;
typedef struct { u8 a[2]; s16 count; u8 b[2]; s8 selector; u8 disabled; u8 c[4]; Entry **entries; } List;
typedef struct { u8 a[0xCAC]; s16 code; u8 b[10]; f32 time; } Action;
typedef struct { u8 a[0x1350]; s32 selector; Action *action; } Actor;
typedef struct { Actor *actor; u8 a[0x1c]; s32 state; } Context;
extern Context *D_0047091C;
s32 FUN_002ca4f0(List *list) {
    Context *ctx=D_0047091C;
    Actor *actor;
    Action *action;
    s32 i,result=-2;
    s16 count;
    Entry *entry;
    Entry **p;
    if (ctx->state != 3) return result;
    {
        actor=ctx->actor;
        if (actor->selector == list->selector) {
            action=actor->action;
            if (action->code != 0x31 || !(action->time <= 20.0f)) {
                if (list->disabled <= 0) {
                    count=list->count;
                    i=0;
                    if (0 < count) {
                        p=list->entries;
                        do {
                            entry=*p;
                            if (entry->kind == 1 && entry->stage == 3) {
                                ctx->state++;
                                result=i;
                                break;
                            }
                            ++i; ++p;
                        } while (i<count);
                    }
                }
            }
        }
    }
    return result;
}