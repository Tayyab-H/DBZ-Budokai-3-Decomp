/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/menu/mn_InputPass.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef unsigned char u8;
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
#endif
extern s16 func_002F4A80();
extern void func_002F4A90();
extern void func_0022CF70();
extern s32 D_00470704;
extern s32 D_0047070C;
extern s32 D_00470708;
extern s32 D_00470238;
extern void func_002F2D50();
extern void func_00133B50(s32, s32);
extern void set_resource_translation_context(s32, s32);
extern void flush_render_queue_records(void);
extern void *D_0047096C;
extern void *func_0022D860(f32, void *);
extern s32 func_002F4A70();
extern void func_002F3210(Task *);
void func_002F2D50(u8 *task);
void func_002F2F00(u8 *task);
void FUN_002f3020(Task *a0) {
    u8 *s4;
    u8 *s3;
    s32 s2;
    u16 *s1;
    u8 *s0;
    s32 v;

    s4 = (u8 *)a0;
    s3 = *(u8 **)((u8 *)a0 + 0x30);
    s0 = (u8 *)D_0047096C;
    flush_render_queue_records();
    func_00133B50(0, 0);
    v = *(s32 *)(s0 + 0x10);
    D_00470704 = v;
    D_0047070C = 0x5000;
    D_00470708 = 0;
    set_resource_translation_context(v, 0x5000);
    D_00470238 = 0;
    func_002F2D50(s3);
    if (*(u8 *)(s3 + 0x60) < 5) {
        s2 = 0;
        s1 = (u16 *)s3;
        s0 = s3;
        do {
            if (*(s16 *)((u8 *)s1 + 0x50) != 0xFFFF) {
                func_0022CF70(*(s32 *)(s0 + 0x4));
            }
            s2++;
            s1 = s1 + 1;
            s0 = s0 + 4;
        } while (s2 < 0x8);
    }
    flush_render_queue_records();
    func_00133B50(0, 0);
    if (func_002F4A80(*(s32 *)(s3 + 0x3C)) == 4) {
        if (func_002F4A70(*(s32 *)(s3 + 0x3C)) != 0) {
            *(void **)(s4 + 0x1C) = ((void *)func_002F3210 == 0) ? 0 : (void *)func_002F3210;
        } else {
            *(u8 *)(s3 + 0x61) = 1;
            *(f32 *)(s3 + 0x40) = 20.0f;
            *(u8 *)(s3 + 0x60) = 5;
            s0 = (u8 *)D_0047096C;
            v = *(s32 *)(s0 + 0x10);
            D_00470704 = v;
            D_0047070C = 0x5000;
            D_00470708 = 0;
            set_resource_translation_context(v, 0x5000);
            D_00470238 = 0;
            if (*(void **)s3 != 0) {
                func_0022D0E0(*(void **)s3, 1);
            }
            *(void **)s3 = func_0022D860(0.0f, *(void **)(*(u8 **)(*(u8 **)(s0 + 0xC) + 0x14) + 0xC));
            if (*(void **)(s3 + 0x28) != 0) {
                func_0022D0E0(*(void **)(s3 + 0x28), 1);
                *(void **)(s3 + 0x28) = 0;
            }
            if (*(void **)(s3 + 0x2C) != 0) {
                func_0022D0E0(*(void **)(s3 + 0x2C), 1);
                *(void **)(s3 + 0x2C) = 0;
            }
            *(void **)(s4 + 0x1C) = ((void *)func_002F2F00 == 0) ? 0 : (void *)func_002F2F00;
        }
        func_002F4A90(*(s32 *)(s3 + 0x3C));
        *(s32 *)(s3 + 0x3C) = 0;
    }
}
