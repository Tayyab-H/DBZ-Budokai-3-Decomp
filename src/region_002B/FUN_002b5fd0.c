/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/menu/mn_help.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed char s8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef signed long s64;
typedef float f32;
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
#define TASK_SET_FUNC(t, f) ((t)->func = ((f) == NULL) ? NULL : (f))
extern Task *register_tcb(TaskFunc func, TaskFunc func2, s32 prio, s32 f10, s32 f14, char *name);
extern void *allocate_pool_block(s32 size, s32 flags, char *file, s32 line);
#endif
typedef struct HelpFile {
    char pad0[4];
    s16 state;           
    char pad6[0x54 - 6];
    void *data;          
} HelpFile;
typedef struct HelpData {
    char pad0[0x14];
    s32 *f14;            
} HelpData;
typedef struct Help {
    Task *ctrl;          
    Task *draw;          
    s32 refs;            
    HelpFile *file0;     
    HelpFile *file1;     
    HelpData *f14;       
    void *f18;           
    s32 pad1C;
    s64 f20;             
    s32 f28;             
    u16 f2C;             
    u16 f2E;             
    char pad30[0x58 - 0x30];
    s8 f58;              
    char pad59[0x60 - 0x59];
} Help;
typedef struct HelpWork {
    f32 scroll;          
    f32 scrollMax;       
    f32 alpha;           
    s32 fC;              
    s32 f10;             
    s32 f14;             
} HelpWork;
extern Help *D_00470908;
extern char D_0046EBF8[];
extern char D_0046EC08[];
extern char D_0046EC18[];
extern f32 D_004E0614[];
extern void func_002B5500(void);
extern void FUN_00143f20(s32, s32, f32);
extern void FUN_00143d60(s32, s32, s32, s32);
void FUN_002b5dc0(Task *t);
void FUN_002b5ed0(void);
void FUN_002b5fd0(s64 mode, s32 kind) {
    Help *g;
    Task *t;
    HelpWork *w;
    s64 m;

    g = D_00470908;
    if (g->ctrl == NULL) {
        FUN_00143f20(0, 0, D_004E0614[0]);
        if (!(D_004E0614[0] <= 0.0f)) {
            FUN_00143d60(0, 0, 0x15, 0);
        }
        g->ctrl = register_tcb((TaskFunc)FUN_002b5ed0, 0, 0x1000, 8, 2, D_0046EBF8);
        func_002B5500();
        g->draw = t = register_tcb(FUN_002b5dc0, 0, 0xEFFF, 8, 2, D_0046EC08);
        t->data.work = w = allocate_pool_block(0x18, 0, D_0046EC18, 0xD9);
    } else {
        t = g->draw;
        w = t->data.work;
        TASK_SET_FUNC(t, FUN_002b5dc0);
    }
    m = (s64)0x08000000 << 32;
    g->f20 = (mode & m) ? m : mode;
    g->f58 = kind;
    g->f28 = 1;
    w->scroll = 0;
    w->scrollMax = 0;
    w->alpha = 0;
    w->fC = 0;
    w->f10 = 0;
    w->f14 = 0;
}
