#include "m2c_prelude.h"
#include "ordered_resource_record.h"
#include <stddef.h>
typedef union {u128 alignment;f32 f[4];} Vector;
typedef struct {
    const void *position;
    u8 reserve[0x1c];
    s16 index,table_slot;
} SceneSpawnArg;
typedef struct {
    u8 reserve[8];
    void (*render)(u8 *);
    void (*retire)(void *);
    OrderedResourceRecord *record;
    u8 reserve14[0xc];
    Vector positions;
    u8 reserve30[0x10];
    OrderedResourceDescriptorRoot *resource;
    s32 reserve44;
    u32 bank;
    u8 reserve4c[0x24];
} SceneSpawn;
typedef struct {s32 side,bone,end;f32 time;} Timer;
extern SceneSpawn *FUN_00215320(s32,s64);
extern void FUN_00212480(u8 *);
extern void FUN_00212650(void *);
extern void *memset_001258f8(void *,s32,u32);
extern void retire_tcb_record(void *);
extern u32 advance_pseudorandom_state(s32);
extern OrderedResourceDescriptorRoot **D_0046FDD0;
extern u8 *D_00470570;
extern s8 D_004703F4;
static inline void spawn_effect(SceneSpawnArg *arg) {
    SceneSpawn *node=FUN_00215320(-1,0x10);
    s32 index=arg->index;
    if(node) {
        void *dest;
        OrderedResourceDescriptorRoot *resource;
        node->render=FUN_00212480;
        node->retire=FUN_00212650;
        dest=&node->positions;
        memset_001258f8(dest,0,0x50);
        resource=D_0046FDD0[index];
        if(resource) node->record=create_ordered_resource_record_with_children(resource,0x04000002,0);
        if(node->record) {
            const void *src=arg->position;
            /* VU0 macro code */
            asm volatile { lqc2 vf1,0(src)
                           sqc2 vf1,0(dest) }
            *(OrderedResourceDescriptorRoot **)((u8 *)dest+0x20)=D_0046FDD0[(s32)arg->table_slot];
            *(u32 *)((u8 *)dest+0x28)=0x03001000u+(u32)(s32)arg->table_slot*32u;
        }
    }
}
void FUN_00216a60(u8 *task) {
    Timer *timer=(Timer *)(task+0x30);
    s32 paused;
    if(D_00470570) paused=*(s32 *)(D_00470570+0x88ec);
    else paused=0;
    if(paused==0) {
        s32 side=timer->side;
        u8 *scene=D_00470570;
        u8 *actor=scene+side*0x2020+0x830;
        f32 step,scaled;
        if(scene) step=*(f32 *)(scene+0x88f0);
        else if(D_004703F4!=3) step=1.0f;
        else step=1.2f;
        scaled=*(f32 *)(actor+0xc9c)*step;
        if(timer->time<(f32)timer->end) {
            f32 random=(f32)(advance_pseudorandom_state(4)&0xfu)/15.0f;
            if((timer->time<10.0f && random<0.5f) || (!(timer->time<10.0f) && random<0.35f)) {
                SceneSpawnArg args;
                Vector position;
                {
                    Vector *out=&position;
                    Vector *src=(Vector *)(actor+timer->bone*0x10+0x650);
                    /* VU0 macro code */
                    asm volatile { lqc2 vf1,0(src)
                                   sqc2 vf1,0(out) }
                }
                args.position=&position;
                args.index=0xe;
                args.table_slot=0;
                spawn_effect(&args);
            }
            timer->time+=scaled;
        } else {
            retire_tcb_record(task);
            ((void **)((u8 *)D_0046FDD0+0x188))[timer->side]=0;
            return;
        }
    }
}
