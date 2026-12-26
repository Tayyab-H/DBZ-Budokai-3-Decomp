#include "m2c_prelude.h"
typedef struct CallbackNode CallbackNode;
typedef struct { u8 prefix[0x38]; s32 state; } CallbackResource;
typedef struct { u8 prefix[0x408]; u8 *matrix; } MatrixOwner;
typedef struct { u8 prefix[8]; MatrixOwner **handle; } CallbackParent;
typedef struct { u8 prefix[8]; CallbackResource *resource; s32 matrix_index; u8 matrix[0x40]; f32 limit,time; } CallbackLocal;
struct CallbackNode { u8 prefix[0x10]; CallbackParent *parent; u8 pad14[0x10]; CallbackNode *prev,*next; u8 pad2C[4]; CallbackLocal local; };
extern s32 D_0047062C;
extern s32 D_0051C770[];
extern f32 D_0051CD24[];
extern void FUN_00208f70(void *);
void FUN_001f1770(CallbackNode *node)
{
    f32 time=node->local.time+D_0051CD24[0];
    CallbackLocal *local;
    node->local.time=time;
    local=&node->local;
    if(!(time<node->local.limit)) {
        CallbackResource *resource=local->resource;
        CallbackParent *parent=node->parent;
        if(resource->state<0) {
            s32 i=0;
            goto test;
loop:
            { s32 *entry=&D_0051C770[i];
              if(*entry==(s32)node) {
                node->next->prev=node->prev;
                node->prev->next=node->next;
                *entry=0;
                --D_0047062C;
                goto unlink_done;
              } }
              ++i;
test:
            if(i<0x100) goto loop;
unlink_done:
            return;
        }
        FUN_00208f70(resource);
        if(parent->handle) {
            MatrixOwner *owner=*parent->handle;
            u8 *dest=local->matrix;
            s32 index=local->matrix_index;
            u8 *src=owner->matrix+index*0x40;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(src)
                lqc2 vf2, 0x10(src)
                lqc2 vf3, 0x20(src)
                lqc2 vf4, 0x30(src)
                sqc2 vf1, 0(dest)
                sqc2 vf2, 0x10(dest)
                sqc2 vf3, 0x20(dest)
                sqc2 vf4, 0x30(dest)
            }
        }
    }
}
