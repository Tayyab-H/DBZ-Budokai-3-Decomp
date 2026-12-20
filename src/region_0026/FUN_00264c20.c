/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/menu/mn_title.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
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
#endif
typedef struct TitleFile {
    char pad0[4];
    s16 state;           
    char pad6[0x54 - 6];
    void *data;          
} TitleFile;
typedef struct Title {
    TitleFile *file[2];  
    Task *task;          
} Title;
typedef struct TitleRes {
    char pad0[0x14];
    s32 *f14;            
    char pad18[0x1C - 0x18];
    s32 *f1C;            
} TitleRes;
typedef struct TitleObj {
    char pad0[0x10];
    f32 f10;             
} TitleObj;
typedef struct TitleData {
    TitleRes *res0;      
    s32 res1;            
    TitleObj *obj0;      
    TitleObj *obj1;      
    s32 f10;             
    f32 timer;           
    u16 flags;           
    u16 wait;            
} TitleData;
typedef struct TitleCam {
    f32 f0;
    f32 f4;
    f32 f8;
    char padC[0x50 - 0xC];
} TitleCam;
extern Title *D_004707D4;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern s32 D_00470238;
extern f32 D_004E0610[];
extern s16 D_004E05F8[];
extern void set_resource_translation_context(s32, s32);
extern void func_002284D0(TitleCam *);
extern void set_audio_route_gain(s32, f32);
extern void request_audio_resource_on_route(s32, s32, s32);
extern void set_audio_route_state(s32, s32);
extern TitleObj *func_0022D860(s32, f32);
extern void func_002661D0(s32, TitleData *);
extern void begin_fade_decrement_with_callbacks(s32, s32, s32);
extern void release_file_request(void *, s32);
extern void func_0022E0B0(void *);
extern void dispatch_registered_resource_format(s32);
extern void call_sif_rpc_operation_0x21(s32);
extern void call_sif_rpc_operation_0x14(s32);
extern void cleanup_audio_routes(s32);
extern void set_render_runtime_word_00470714(s32);
void FUN_00264a80(Task *t);
void FUN_00264480(Task *t);
void FUN_00264c20(Task *t) {
    Title *g;
    TitleData *d;
    s32 v;
    s32 c;

    g = D_004707D4;
    d = (TitleData *)&t->data;
    if (d->wait != 0) {
        if ((d->wait & 0xFFFF) == 10) {
            cleanup_audio_routes(-1);
        }
        d->wait--;
        return;
    }
    if (g->file[1]->state != 3) {
        return;
    }
    begin_fade_decrement_with_callbacks(-1, 0, 0);
    d->res0 = g->file[0]->data;
    g->file[0]->data = NULL;
    release_file_request(g->file[0], 0);
    d->res1 = (s32)g->file[1]->data;
    g->file[1]->data = NULL;
    release_file_request(g->file[1], 0);
    func_0022E0B0(d->res0);
    dispatch_registered_resource_format(d->res1);
    call_sif_rpc_operation_0x21(-1);
    call_sif_rpc_operation_0x14(0);
    cleanup_audio_routes(-1);
    if (D_004E05F8[0] != 0) {
        set_render_runtime_word_00470714(1);
    } else {
        set_render_runtime_word_00470714(0);
    }
    d->obj0 = NULL;
    d->obj1 = NULL;
    func_002284D0(NULL);
    D_00470704 = v = d->res1;
    D_0047070C = c = 0x1000;
    D_00470708 = 0;
    set_resource_translation_context(v, c);
    D_00470238 = 0;
    if (d->flags & 1) {
        d->obj0 = func_0022D860(d->res0->f14[0], 500.0f);
        func_002661D0(1, d);
        TASK_SET_FUNC(t, FUN_00264480);
    } else {
        d->obj0 = func_0022D860(d->res0->f14[0], 0.0f);
        set_audio_route_gain(0, D_004E0610[0]);
        request_audio_resource_on_route(0, 0x210AC, 0);
        set_audio_route_state(0, 0);
        TASK_SET_FUNC(t, FUN_00264a80);
    }
}
