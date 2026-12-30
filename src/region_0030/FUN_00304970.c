#include "m2c_prelude.h"
typedef struct Task Task;
typedef void (*Callback)(Task *);
struct Task { u8 pad[0x1c]; Callback cb; u8 pad20[0x10]; u8 data[0x20]; };
typedef struct Request { u8 pad[0x48]; s32 d48; u8 pad4c[8]; s32 d54; } Request;
typedef struct Position { f32 x,y; u8 pad[12]; } Position;
typedef struct Scene { u8 pad0[0x18]; Request *request[3]; u8 pad24[0x1c]; Task *task40,*task44; s32 mode; u8 pad4c[0x1a]; s16 index; s32 active; u8 pad6c[0x10]; s32 special; u8 pad80[0x34]; s32 scale0; u8 padb8[0x24]; s32 count; s32 padd0; s32 scale1; u8 pade8[0x2c]; s32 scale2; u8 pad118[0x2c]; s32 scale3; u8 pad148[0x1b0]; } Scene;
extern void FUN_00143870(void *);
extern void FUN_001439c0(void *);
extern void FUN_00143b50(s32,s32);
extern void FUN_00143d60(s32,s32,s32,s32 *);
extern void FUN_00143f20(s32,s32,f32);
extern void begin_fade_decrement(s32,s32);
extern void *memset_001258f8(void *,s32,u32);
extern Task *register_tcb(Callback,Callback,u32,u32,u32,const char *);
extern void release_file_request(void *,s32);
extern s32 D_00470328;
extern Scene *D_00470974;
extern f32 D_004E0614[];
extern s8 D_005D0082[];
extern const char D_0046F960[],D_0046F980[];
extern void FUN_00300d20(Task *),FUN_00301530(Task *),FUN_00302450(Task *),FUN_00303a30(Task *);
void FUN_00304970(Task *task) {
    s32 pair[5];
    s32 single[4];
    s32 *state=(s32 *)task->data;
    u8 *payload;
    Task *p;
    Scene *scene;
    switch(*state) {
        case 0:
            scene=D_00470974;
            pair[0]=1;
            pair[2]=scene->request[0]->d48;
            pair[4]=scene->request[0]->d54;
            pair[1]=scene->request[1]->d48;
            pair[3]=scene->request[1]->d54;
            FUN_001439c0(pair);
            ++*state;
            return;
        case 1:
            if(D_00470328) return;
            scene=D_00470974;
            single[0]=1;
            single[1]=scene->request[2]->d48;
            single[2]=scene->request[2]->d54;
            FUN_00143870(single);
            ++*state;
            return;
        case 2:
            if(D_00470328) return;
            FUN_00143b50(10,1);
            release_file_request(D_00470974->request[0],0);
            release_file_request(D_00470974->request[1],0);
            release_file_request(D_00470974->request[2],0);
            D_00470974->request[0]=0;
            D_00470974->request[1]=0;
            D_00470974->request[2]=0;
            *state=0;
    }
    D_00470974->task44=register_tcb(0,0,0x3010,0x200,0x2000,D_0046F960);
    payload=D_00470974->task44->data;
    memset_001258f8(payload,0,0x1c);
    *(f32 *)(payload+0x18)=(f32)*D_005D0082/3.0f;
    D_00470974->task40=register_tcb(0,0,0x3020,0x200,0x2000,D_0046F980);
    payload=D_00470974->task40->data;
    memset_001258f8(payload,0,0x20);
    begin_fade_decrement(-1,0);
    scene=D_00470974;
    switch(scene->mode) {
        case 0:
            scene->special=0;
            D_00470974->count=3;
            p=D_00470974->task44;
            *(s32 *)(p->data+0)=0;
            *(s32 *)(p->data+4)=0;
            *(f32 *)(p->data+8)=100.0f;
            p=D_00470974->task40;
            p->cb=(FUN_00301530==0)?0:FUN_00301530;
            task->cb=(FUN_00303a30==0)?0:FUN_00303a30;
            FUN_00143f20(1,0,*D_004E0614);
            if(!(*D_004E0614<=0.0f)) FUN_00143d60(1,0,6,0);
            D_00470974->active=1;
            break;
        case 3:
            scene->special=1;
            scene=D_00470974;
            scene->count=4;
            scene->scale1=1000;
            D_00470974->scale0=1000;
            D_00470974->scale2=1000;
            D_00470974->scale3=1000;
            scene=D_00470974;
            {
                s32 index=scene->index;
                Task *target=scene->task44;
                const Position *row=(const Position *)((u8 *)scene+index*20+0x2f8);
                f32 y=row->y;
                f32 x=row->x;
                u8 *output=target->data;
                *(f32 *)(output+0)=x;
                *(f32 *)(output+4)=y;
                *(s32 *)(output+8)=0;
            }
            p=D_00470974->task40;
            p->cb=(FUN_00300d20==0)?0:FUN_00300d20;
            task->cb=(FUN_00302450==0)?0:FUN_00302450;
            *(f32 *)(payload+4)=1.0f;
            break;
    }
}
