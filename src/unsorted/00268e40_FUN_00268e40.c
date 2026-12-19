#include "m2c_prelude.h"
#include <stddef.h>

typedef struct RenderRecordNode RenderRecordNode;
typedef struct Obj {
    RenderRecordNode *primary;
    RenderRecordNode *after[2];
    u8 other_nodes[0x20];
    RenderRecordNode *before[2];
    u8 other_tail_nodes[0x10];
    void *scene_task;
    f32 timer;
    s32 route;
    u8 cue_started, mode_a, mode_b, selected, reserved, status;
} Obj;
typedef struct MenuTask MenuTask;
typedef struct tcb_record tcb_record;
typedef void (*MenuCallback)(u8 *);
struct MenuTask {
    u8 prefix[0x1C];
    MenuCallback callback;
    u8 remainder[0x10];
    Obj *payload;
};
typedef union {
    s128 aligned;
    u32 keys[4];
} CueTable;
typedef char layouts[(offsetof(Obj, before) == 0x2C &&
    offsetof(Obj, scene_task) == 0x44 && offsetof(Obj, route) == 0x4C &&
    offsetof(Obj, selected) == 0x53 && sizeof(Obj) == 0x58 &&
    offsetof(MenuTask, payload) == 0x30) ? 1 : -1];

s32 FUN_00143d60(s32, s32, s32, s32 *);
s32 FUN_00143f20(s32, s32, f32);
void FUN_00267e00(Obj *);
void FUN_00268170(u8 *);
void FUN_002682e0(Obj *);
void FUN_00268550(Obj *);
void FUN_00280690(void);
void FUN_002b5fd0(u64, u8);
void FUN_002c0490(void *, s64);
void advance_render_animation_node(RenderRecordNode *, f32);
void cleanup_audio_routes(s32);
void collect_render_queue_records(u8 *);
void flush_render_queue_records(void);
s32 get_audio_route_state(s32);
s32 request_audio_resource_on_route(s32, u32, s32);
void set_audio_route_gain(s32, f32);
void set_audio_route_state(s32, s8);
void set_resource_translation_context(u8 *, s32);
extern const CueTable D_00452EA0;
extern s32 D_00470238;
extern u8 *D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_004707DC;
extern s32 D_00492FC0[];
extern u16 D_00492FCE[];
extern u16 D_00492FD2[];
extern u16 D_00493032[];
extern s32 D_00493078[];
extern u16 D_00493086[];
extern u16 D_0049308A[];
extern u16 D_004930EA[];
extern f32 D_004E0614[];
extern f32 D_004E0618[];
extern void FUN_00268bf0(u8 *);
extern void FUN_00268d00(u8 *);

void FUN_00268e40(tcb_record *arg0)
{
    Obj *obj;
    s32 i;
    s32 j;
    RenderRecordNode *node;
    u16 first, second;
    u32 buttons;
    u8 *resource;
    u32 choice;
    MenuCallback callback;

    first = D_00492FCE[0];
    obj = ((MenuTask *)arg0)->payload;
    if ((first | D_00493086[0]) & 1)
        FUN_002b5fd0(0x0080004000040000ULL, 3);
    resource = *(u8 **)(D_004707DC + 0xC);
    D_00470704 = resource;
    D_0047070C = 0x1000;
    D_00470708 = 0;
    set_resource_translation_context(resource, 0x1000);
    D_00470238 = 0;
    node = obj->primary;
    if (node) {
        advance_render_animation_node(node, 1.0f);
        collect_render_queue_records((u8 *)node);
    }
    i = 0;
    do {
        node = obj->before[i];
        if (node) {
            advance_render_animation_node(node, 1.0f);
            collect_render_queue_records((u8 *)node);
        }
        ++i;
    } while (i < 2);
    FUN_00268170((u8 *)obj);
    FUN_00267e00(obj);
    j = 0;
    do {
        node = obj->after[j];
        if (node) {
            advance_render_animation_node(node, 1.0f);
            collect_render_queue_records((u8 *)node);
        }
        ++j;
    } while (j < 2);
    flush_render_queue_records();
    second = D_00493086[0];
    first = D_00492FCE[0];
    buttons = first | second;
    if (buttons & 0x4000) {
        choice = obj->selected;
        if (choice == 0) {
            if (first & 0x4000)
                goto confirm;
            FUN_00143f20(0, 0, D_004E0614[0]);
            if (!(D_004E0614[0] <= 0.0f))
                FUN_00143d60(0, 0, 6, 0);
            return;
        }
        if (choice == 2) {
            if (second & 0x4000)
                goto confirm;
            FUN_00143f20(0, 0, D_004E0614[0]);
            if (!(D_004E0614[0] <= 0.0f))
                FUN_00143d60(0, 0, 6, 0);
            return;
        }
        if (choice == 1) {
            if (D_00492FC0[0] == 3 && D_00493078[0] == 3)
                goto confirm;
            FUN_00143f20(0, 0, D_004E0614[0]);
            if (!(D_004E0614[0] <= 0.0f))
                FUN_00143d60(0, 0, 6, 0);
            return;
        }
confirm:
        FUN_00143f20(0, 0, D_004E0614[0]);
        if (!(D_004E0614[0] <= 0.0f))
            FUN_00143d60(0, 0, 3, 0);
        FUN_00268550(obj);
        cleanup_audio_routes(obj->route);
        FUN_00280690();
        callback = FUN_00268d00;
        if (callback == 0)
            callback = 0;
        else
            callback = FUN_00268d00;
        ((MenuTask *)arg0)->callback = callback;
        return;
    }
    if (buttons & 0x1000) {
        FUN_00143f20(0, 0, D_004E0614[0]);
        if (!(D_004E0614[0] <= 0.0f))
            FUN_00143d60(0, 0, 5, 0);
        FUN_002682e0(obj);
        cleanup_audio_routes(obj->route);
        FUN_002c0490(obj->scene_task, -1);
        callback = FUN_00268bf0;
        if (callback == 0)
            callback = 0;
        ((MenuTask *)arg0)->callback = callback;
        return;
    }
    if (((D_00492FD2[0] | D_00493032[0]) | (D_0049308A[0] | D_004930EA[0])) & 0x50) {
        CueTable lookup;
        FUN_00143f20(0, 0, D_004E0614[0]);
        if (!(D_004E0614[0] <= 0.0f))
            FUN_00143d60(0, 0, 2, 0);
        if (((D_00492FD2[0] | D_00493032[0]) | (D_0049308A[0] | D_004930EA[0])) & 0x10) {
            choice = obj->selected;
            if (choice != 0)
                obj->selected = choice - 1;
            else
                obj->selected = 3;
        } else {
            choice = obj->selected;
            if (choice == 3)
                obj->selected = 0;
            else
                obj->selected = choice + 1;
        }
        FUN_002c0490(obj->scene_task, (s16)(obj->selected + 1));
        lookup = D_00452EA0;
        obj->route = request_audio_resource_on_route(1, lookup.keys[obj->selected] | 0x20000u, 0);
        set_audio_route_gain(obj->route, D_004E0618[0]);
        set_audio_route_state(obj->route, 0);
        obj->cue_started = obj->selected + 1;
        return;
    }
    if (obj->cue_started == 0 && get_audio_route_state(obj->route) == 5) {
        CueTable lookup;
        FUN_002c0490(obj->scene_task, (s16)(obj->selected + 1));
        lookup = D_00452EA0;
        obj->route = request_audio_resource_on_route(1, lookup.keys[obj->selected] | 0x20000u, 0);
        set_audio_route_gain(obj->route, D_004E0618[0]);
        set_audio_route_state(obj->route, 0);
        obj->cue_started = obj->selected + 1;
    }
}
