#include "m2c_prelude.h"

typedef struct Obj { void *next; void *prev; u32 flags; } Obj;

void FUN_00209390(void *arg0)
{
    void *node;
    Obj *obj;
    void *child;
    void *owner;
    void *end;
    node = *(void **)((u8 *)arg0 + 0x30);
    if (node != 0) {
        do {
            obj = *(void **)((u8 *)node + 8);
            if ((*(u32 *)((u8 *)*(void **)((u8 *)obj + 0x14) + 4) & 0xFFFF0000) == 0x10000) {
                if (!(obj->flags & 0x8000)) {
                    obj->flags = obj->flags | 0x8000;
                    end = (u8 *)obj + 0x30;
                    child = *(void **)((u8 *)obj + 0x28);
                    if (child != end) {
                        do {
                            *(u32 *)((u8 *)child + 8) |= 0x4000;
                            child = *(void **)child;
                        } while (child != end);
                    }
                    owner = *(void **)((u8 *)obj + 0x18);
                    if (owner != 0) {
                        **(void ***)((u8 *)obj + 4) = *(void **)obj;
                        *(void **)((u8 *)*(void **)obj + 4) = *(void **)((u8 *)obj + 4);
                        --*(s32 *)((u8 *)owner + 0x4C);
                    }
                }
            }
            node = *(void **)node;
        } while (node != 0);
    }
}
