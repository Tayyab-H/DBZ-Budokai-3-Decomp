/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/menu/mn_pracmode.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef unsigned char u8;
typedef signed int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
#ifndef MENU_MENU_H
#define MENU_MENU_H
typedef struct TaskData {
    void *work;      
    s32 wait;        
} TaskData;
typedef struct Task {
    char name[16];               
    s32 f10;                     
    s32 f14;                     
    s32 prio;                    
    void (*func)(struct Task *);   
    void (*func2)(struct Task *);  
    struct Task *prev;           
    struct Task *next;           
    s32 f2C;                     
    TaskData data;               
} Task;
typedef void (*TaskFunc)(Task *);
extern void retire_tcb_record(Task *task);
extern void release_pool_block(void *p);
#endif
typedef struct PracModeGlobal {
    void *file[2];
    void *f8;
    void *fC;
    Task *task;
} PracModeGlobal;
typedef struct PracModeWork {
    char pad0[0x54];
    void *f54;
    char pad58[0x5E - 0x58];
    u8 f5E;
    u8 f5F;
    char pad60[4];
    u8 f64;
    char pad65[0x6C - 0x65];
} PracModeWork;
extern PracModeGlobal *D_0047090C;
extern void func_002B7DC0(PracModeWork *);
extern void FUN_002c04b0(void *);
extern void FUN_002b5ef0(void);
void FUN_002b96f0(void) {
    PracModeGlobal *g = D_0047090C;
    PracModeWork *w;

    if (g != NULL) {
        w = g->task->data.work;
        if (g->task != NULL) {
            func_002B7DC0(w);
            FUN_002c04b0(w->f54);
            release_pool_block(w);
            retire_tcb_record(g->task);
            if (g->f8 != NULL) {
                release_pool_block(g->f8);
            }
            if (g->fC != NULL) {
                release_pool_block(g->fC);
            }
        }
        release_pool_block(g);
        D_0047090C = NULL;
        FUN_002b5ef0();
    }
}
