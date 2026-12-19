#include "m2c_prelude.h"
#include "progress_menu_task.h"

s32 FUN_00143d60(s32, s32, s32, s32 *);
s32 FUN_00143f20(s32, s32, f32);
s32 FUN_0026d510(void);
void FUN_0026d520(s8);
void FUN_0026d530(s32, s32);
void FUN_0026d9c0(u8 *, s32);
void FUN_002735d0(void);
void FUN_00273e20(void);
void FUN_00274120(void);
void FUN_00284040(s32);
void FUN_00284060(s32, s32);
void FUN_002b5fd0(u64, u8);
u32 advance_pseudorandom_state(s32);
s32 request_audio_resource_on_route(s32, u32, s32);
void set_audio_route_gain(s32, f32);
void set_audio_route_state(s32, char);
extern s8 D_00452FB0[2][28];
extern u32 D_00452FF0[2][28];
extern M2C_UNK D_00452FBC[];
extern M2C_UNK D_00452FC0[];
extern M2C_UNK D_00453020[];
extern M2C_UNK D_00453030[];
extern u8 *D_00470808;
extern u16 D_00492FCE[];
extern u16 D_00492FD2[];
extern u16 D_00493032[];
extern u16 D_00493086[];
extern u16 D_0049308A[];
extern u16 D_004930EA[];
extern f32 D_004E0614[];
extern f32 D_004E0618[];
extern u8 D_004E066D[];
extern u8 D_0058F680[];
extern void FUN_00274c10(u8 *);
extern void FUN_00274e70(u8 *);

#define MENU_CUE(kind) do { \
    FUN_00143f20(0, 0, D_004E0614[0]); \
    if (!(D_004E0614[0] <= 0.0f)) { \
        FUN_00143d60(0, 0, (kind), 0); \
    } \
} while (0)

#define AUDIO_SEQUENCE(column, kind) do { \
    u8 *record; \
    u32 slot; \
    u32 audio_id; \
    slot = advance_pseudorandom_state(0x20) & 3u; \
    record = D_00470808 + 0x1FC; \
    M2C_FIELD(record, s32 *, 0x10) = D_00452FB0[(u8)FUN_0026d510()][(column) + slot]; \
    FUN_0026d530(1, (kind)); \
    audio_id = D_00452FF0[(u8)FUN_0026d510()][(column) + slot]; \
    set_audio_route_gain(1, D_004E0618[0]); \
    set_audio_route_state(1, 0); \
    request_audio_resource_on_route(1, audio_id | 0x20000u, 0); \
} while (0)

typedef struct {
    s32 item;
    s32 preview;
    s32 unlock_threshold;
    s32 extra;
    u32 flags;
} PurchaseMenuEntry;

typedef struct { u8 existing[0x98]; s32 balance; s32 purchase_points; } PurchaseProfileHeader;

void FUN_00275230(u8 *arg0) {
    s32 *taskState;
    RawMenuStep var_s3;
    RawMenuStep var_v0;
    s32 temp_a0;
    s32 temp_a0_3;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a1_3;
    s32 temp_a1_4;
    s32 temp_a2;
    s32 temp_s0;
    s32 temp_s0_2;
    u32 var_s4;
    u32 temp_s3;
    s32 temp_s3_2;
    s32 temp_s3_3;
    s32 temp_s3_4;
    s32 temp_s3_5;
    s32 var_a0;
    s32 var_s1;
    s32 secondPreviewMode;
    u32 temp_a3;
    s32 var_a1;
    u8 *temp_s1;
    u8 *temp_s4;
    u8 *temp_s4_2;
    PurchaseMenuEntry *temp_s4_3;
    u8 *scene;

    taskState = (s32 *) (arg0 + 0x30);
    scene = D_00470808;
    M2C_FIELD(scene, u32 *, 0x1D4) += 1u;
    scene = D_00470808;
    M2C_FIELD(scene, u32 *, 0x204) += 1u;
    scene = D_00470808;
    M2C_FIELD(scene, u32 *, 0x234) += 1u;
    scene = D_00470808;
    M2C_FIELD(scene, u32 *, 0x264) += 1u;
    scene = D_00470808;
    M2C_FIELD(scene, u32 *, 0x294) += 1u;
    scene = D_00470808;
    M2C_FIELD(scene, u32 *, 0x2C4) += 1u;
    scene = D_00470808;
    M2C_FIELD(scene, u32 *, 0x3B4) += 1u;
    FUN_00274120();
    scene = D_00470808;
    M2C_FIELD(scene, u32 *, 0x2F4) += 1u;
    scene = D_00470808;
    M2C_FIELD(scene, u32 *, 0x324) += 1u;
    scene = D_00470808;
    M2C_FIELD(scene, u32 *, 0x354) += 1u;
    scene = D_00470808;
    M2C_FIELD(scene, u32 *, 0x384) += 1u;
    FUN_00273e20();
    var_s4 = ((*D_00492FD2) | (*D_00493032)) | ((*D_0049308A) | (*D_004930EA));
    temp_s3 = (*D_00492FCE) | (*D_00493086);
    if (temp_s3 & 0x1000) {
        scene = D_00470808;
        M2C_FIELD(scene, s32 *, 0x2F4) = 0;
        M2C_FIELD(scene, s32 *, 0x2EC) = 8;
        M2C_FIELD(scene, s32 *, 0x2FC) = 0x32;
        M2C_FIELD(scene, s32 *, 0x300) = 0x31;
        scene = D_00470808;
        M2C_FIELD(scene, s32 *, 0x324) = 0;
        M2C_FIELD(scene, s32 *, 0x31C) = 0x34;
        scene = D_00470808;
        M2C_FIELD(scene, s32 *, 0x354) = 0;
        M2C_FIELD(scene, s32 *, 0x34C) = 0x37;
        AUDIO_SEQUENCE(16, 4);
        ((MenuTask *) arg0)->step.raw = FUN_00274e70 == 0 ? 0 : FUN_00274e70;
        MENU_CUE(0x16);
    }
    if (temp_s3 & 0x4000) {
        scene = D_00470808;
        M2C_FIELD(scene, s32 *, 0x2F4) = 0;
        M2C_FIELD(scene, s32 *, 0x2EC) = 8;
        M2C_FIELD(scene, s32 *, 0x2FC) = 0x32;
        M2C_FIELD(scene, s32 *, 0x300) = 0x31;
        if (taskState[2] != 0) {
            var_s1 = 0x34;
            secondPreviewMode = 0x37;
            AUDIO_SEQUENCE(16, 4);
            var_s3 = &FUN_00274e70;
            FUN_00143f20(0, 0, (*D_004E0614));
            if (!((*D_004E0614) <= 0.0f)) {
                FUN_00143d60(0, 0, 0x16, 0);
            }
        } else {
            u8 *temp_s3_6;

            var_s1 = 0x35;
            secondPreviewMode = 0x37;
            AUDIO_SEQUENCE(12, 3);
            FUN_002735d0();
            scene = D_00470808;
            temp_s4_3 = ((PurchaseMenuEntry **) (scene + 0x1B8))[M2C_FIELD(scene, s32 *, 0x68)];
            var_a0 = M2C_FIELD(temp_s4_3, s32 *, 8) / 100;
            FUN_00284040(var_a0 < 100 ? 100 : var_a0);
            scene = D_00470808;
            temp_a3 = (u32) temp_s4_3->unlock_threshold;
            temp_a0 = M2C_FIELD(scene, s32 *, 0x70);
            FUN_00284060(temp_a0, (s32) ((u32) temp_a0 - temp_a3));
            scene = D_00470808;
            M2C_FIELD(scene, u32 *, 0x70) -= (u32) temp_s4_3->unlock_threshold;
            scene = D_00470808;
            temp_a2 = M2C_FIELD(scene, s32 *, 0x50);
            temp_s3_6 = D_0058F680 + (temp_a2 * 0xD680);
            M2C_FIELD(temp_s3_6, s32 *, 0x98) = M2C_FIELD(scene, s32 *, 0x70);
            M2C_FIELD(temp_s3_6, u32 *, 0x9C) += (u32) (temp_s4_3->unlock_threshold / 100);
            if (M2C_FIELD(temp_s3_6, s32 *, 0x9C) < 0) {
                ((PurchaseProfileHeader *) temp_s3_6)->purchase_points = 0x7FFFFFFF;
            }
            temp_a1_4 = temp_s4_3->preview;
            var_a1 = temp_s3_6[temp_a1_4 + 0xD41D];
            if (var_a1 < D_004E066D[temp_a1_4 * 0x28]) {
                var_a1 += 1;
            }
            temp_s3_6[temp_a1_4 + 0xD41D] = (u8) var_a1;
            scene = D_00470808;
            M2C_FIELD(scene, u32 *, 0x5C) += 1u;
            FUN_0026d520(1);
            FUN_0026d9c0(temp_s3_6, temp_s4_3->preview);
            FUN_00143f20(0, 0, (*D_004E0614));
            if (!((*D_004E0614) <= 0.0f)) {
                FUN_00143d60(0, 0, 3, 0);
            }
            if (temp_s4_3->item == 0x242) {
                var_s3 = &FUN_00274c10;
            } else {
                var_s3 = &FUN_00274e70;
                M2C_FIELD(temp_s4_3, s32 *, 0x10) = (s32) (M2C_FIELD(temp_s4_3, s32 *, 0x10) | 1);
                M2C_FIELD(temp_s4_3, s32 *, 0x10) = (s32) (M2C_FIELD(temp_s4_3, s32 *, 0x10) & ~2);
            }
        }
        scene = D_00470808;
        M2C_FIELD(scene, s32 *, 0x324) = 0;
        M2C_FIELD(scene, s32 *, 0x31C) = var_s1;
        scene = D_00470808;
        M2C_FIELD(scene, s32 *, 0x354) = 0;
        M2C_FIELD(scene, s32 *, 0x34C) = secondPreviewMode;
        if (var_s3 == NULL) {
            var_s3 = NULL;
        }
        ((MenuTask *) arg0)->step.raw = var_s3;
        return;
    }
    if (temp_s3 & 1) {
        FUN_00143f20(0, 0, (*D_004E0614));
        if (!((*D_004E0614) <= 0.0f)) {
            FUN_00143d60(0, 0, 3, 0);
        }
        FUN_002b5fd0(((u64)0x800040 << 32) | 0x80000u, 3);
        var_s4 = 0;
    }
    switch (var_s4 & 0xF0) {
    case 0x10:
        taskState[2] = (s32) (taskState[2] ^ 1);
        FUN_00143f20(0, 0, (*D_004E0614));
        if ((*D_004E0614) <= 0.0f) {
            break;
        }
        FUN_00143d60(0, 0, 2, 0);
        return;
    case 0x40:
        taskState[2] = (s32) (taskState[2] ^ 1);
        FUN_00143f20(0, 0, (*D_004E0614));
        if (!((*D_004E0614) <= 0.0f)) {
            FUN_00143d60(0, 0, 2, 0);
        }
        break;
    }
}
