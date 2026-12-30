#include "m2c_prelude.h"

s32 get_resource_header_entry(u8 *, s32);
void initialize_effect_template_records_for_mask(u32);
void *memset_001258f8(void *, s32, u32);
void prepare_dual_context_records(s32);
void register_dynamic_callback_record_for_index(s32);
typedef struct { u8 prefix[0x20]; s32 flags; } ScenePriorityPrefix;
u8 *register_priority_ordered_record(u32, const char *, void *, void (*)(), void (*)());
void register_static_callback_record_for_index(s32);
typedef struct { f32 x, y, z, w; } FlareTemplate;
extern FlareTemplate D_0044A880[];
typedef struct { u8 prefix[0x10]; f32 v[4]; FlareTemplate *template; u8 pad24[4]; s32 image; u8 tail[0x54]; } SceneFlarePayload;
typedef struct { u8 prefix[8]; s32 list_index; u8 tail[0x14]; } SceneFlareTuple;
typedef struct { u8 prefix[0x1C]; SceneFlareTuple tuples[2]; } SceneBank;
extern SceneBank D_0044AE50[];
extern void (*D_0044B470[20])(void);
extern char D_00469898[];
extern char D_004698C0[];
extern char D_004698D0[];
extern s32 D_0051CCE0[];
extern u8 *D_0051CD0C[];
extern s32 D_0051CD14[];
extern s32 D_0051CD20[];
typedef struct { u8 pad[0x80]; s32 ground, statics, dynamic, background, total; } SceneCounts;
typedef struct { s8 kind; u8 data[0x1F]; } SceneCommand;
typedef struct { u8 prefix[0x10]; s32 count; u8 pad14[8]; SceneCommand *commands; } SceneCommandSet;
typedef struct { u8 prefix[0x1C]; SceneCommandSet **sets; } SceneResource;
typedef struct { u32 value; u32 extra; } ScenePair;
typedef struct { SceneResource *resource; s32 count; ScenePair pairs[]; } SceneEntryHeader;
typedef struct { u8 prefix[4]; SceneEntryHeader *header; u8 tail[0x18]; } SceneEffectEntry;
typedef struct { u8 pad0[4]; SceneCounts *counts; u8 pad8[4]; SceneEffectEntry *entries; u8 tail[0x14]; } SceneContextRow;
#define CURRENT_SCENE_ROW (((SceneContextRow *)*D_0051CD14)[*D_0051CD20])
extern void FUN_001f0a50();
extern void FUN_001f0e20();
extern void FUN_001f2fd0();
extern void FUN_001f3180();
extern void FUN_001f3a60();
extern void FUN_001f3c10();

void initialize_scene_effect_callback_records_for_current_row(void) {
    void (*temp_v1)(void);
    s32 temp_s1;
    s32 temp_s2_3;
    s32 temp_s2_2;
    s32 var_a2;
    s32 temp_s1_2;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s1_2;
    s32 var_t0_2;
    s32 var_v1;
    s32 var_v1_2;
    u8 *temp_s0_2;
    SceneFlarePayload *temp_s0_3;
    SceneCommandSet *temp_t1;
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 *temp_v0_3;
    u8 *temp_v0_4;
    SceneEntryHeader *temp_v1_2;
    s32 var_t0;
    u8 *temp_v1_5;
    u8 *temp_v1_4;
    SceneFlareTuple *flare;

    initialize_effect_template_records_for_mask(0x3C00);
    prepare_dual_context_records(1);
    temp_v1 = D_0044B470[*D_0051CCE0];
    if (temp_v1 != NULL) {
        temp_v1();
        return;
    }
    {
    SceneContextRow *temp_s2;
    s32 var_s1;
    u8 *temp_s0;
    temp_s2 = &CURRENT_SCENE_ROW;
    var_s1 = 0;
    goto ground_test;
ground_body:
    {
        SceneEffectEntry **entries = &CURRENT_SCENE_ROW.entries;
        temp_s0 = (u8 *)&(*entries)[var_s1];
        temp_v1_2 = ((SceneEffectEntry *)temp_s0)->header;
        var_a2 = 0;
        goto clear_test;
clear_pair:
        temp_v1_2->pairs[var_a2++].value = 0;
clear_test:
        if (var_a2 < temp_v1_2->count) goto clear_pair;
        temp_v0_2 = register_priority_ordered_record(0x80000000u, D_004698D0, temp_s0, &FUN_001f3a60, &FUN_001f3c10);
        ((ScenePriorityPrefix *)temp_v0_2)->flags &= ~0x10;
        ((ScenePriorityPrefix *)temp_v0_2)->flags |= 0x10;
        temp_t1 = *((SceneEffectEntry *)temp_s0)->header->resource->sets;
        var_v1 = 0;
        if (temp_t1 != NULL) {
            var_t0 = 0;
            goto ground_card_test;
        ground_card_body:
            if (temp_t1->commands[(u32)var_t0].kind == 0x58) {
                var_v1 |= 0x200;
            }
            ++var_t0;
        ground_card_test:
            if (var_t0 < temp_t1->count) goto ground_card_body;
        }
        var_s1 += 1;
        M2C_FIELD(temp_v0_2, s32 *, 0x20) = (s32) (M2C_FIELD(temp_v0_2, s32 *, 0x20) & ~var_v1);
        M2C_FIELD(temp_v0_2, s32 *, 0x20) = (s32) (M2C_FIELD(temp_v0_2, s32 *, 0x20) | var_v1);
    }
ground_test:
    if (var_s1 < temp_s2->counts->ground) goto ground_body;
    }
    temp_v1_5 = M2C_FIELD(((*D_0051CD14) + ((*D_0051CD20) * 0x24)), u8 **, 4);
    temp_s1 = M2C_FIELD(temp_v1_5, s32 *, 0x80);
    temp_s2_2 = M2C_FIELD(temp_v1_5, s32 *, 0x84);
    var_s0 = temp_s1;
    goto static_test;
static_body:
    register_static_callback_record_for_index(var_s0);
    ++var_s0;
static_test:
    if (var_s0 < (s32)((u32)temp_s2_2 + (u32)temp_s1)) goto static_body;
    temp_v1_4 = M2C_FIELD(((*D_0051CD14) + ((*D_0051CD20) * 0x24)), u8 **, 4);
    temp_s2_3 = M2C_FIELD(temp_v1_4, s32 *, 0x8C);
    temp_s2_2 = (s32)((u32)M2C_FIELD(temp_v1_4, s32 *, 0x80) + (u32)M2C_FIELD(temp_v1_4, s32 *, 0x84));
    var_s1_2 = temp_s2_2;
    goto background_test;
background_body:
    {
        SceneEffectEntry **entries = &CURRENT_SCENE_ROW.entries;
        temp_s0_2 = (u8 *)&(*entries)[var_s1_2];
        temp_v0_3 = register_priority_ordered_record(0x81000000u, D_004698C0, temp_s0_2, &FUN_001f2fd0, &FUN_001f3180);
        M2C_FIELD(temp_v0_3, s32 *, 0x20) = (s32) (M2C_FIELD(temp_v0_3, s32 *, 0x20) & ~0x40);
        M2C_FIELD(temp_v0_3, s32 *, 0x20) = (s32) (M2C_FIELD(temp_v0_3, s32 *, 0x20) | 0x40);
        temp_t1 = *((SceneEffectEntry *)temp_s0_2)->header->resource->sets;
        var_v1_2 = 0;
        if (temp_t1 != NULL) {
            var_t0_2 = 0;
            goto background_card_test;
        background_card_body:
            if (temp_t1->commands[(u32)var_t0_2].kind == 0x58) {
                var_v1_2 |= 0x200;
            }
            ++var_t0_2;
        background_card_test:
            if (var_t0_2 < temp_t1->count) goto background_card_body;
        }
        var_s1_2 += 1;
        M2C_FIELD(temp_v0_3, s32 *, 0x20) = (s32) (M2C_FIELD(temp_v0_3, s32 *, 0x20) & ~var_v1_2);
        M2C_FIELD(temp_v0_3, s32 *, 0x20) = (s32) (M2C_FIELD(temp_v0_3, s32 *, 0x20) | var_v1_2);
    }
background_test:
    if (var_s1_2 < (s32)((u32)temp_s2_3 + (u32)temp_s2_2)) goto background_body;
    temp_v1_5 = M2C_FIELD(((*D_0051CD14) + ((*D_0051CD20) * 0x24)), u8 **, 4);
    temp_s1_2 = M2C_FIELD(temp_v1_5, s32 *, 0x90);
    var_s0_2 = (s32)((u32)temp_s1_2 - (u32)M2C_FIELD(temp_v1_5, s32 *, 0x88));
    goto dynamic_test;
dynamic_body:
    register_dynamic_callback_record_for_index(var_s0_2);
    ++var_s0_2;
dynamic_test:
    if (var_s0_2 < temp_s1_2) goto dynamic_body;
    { u8 *q = (u8 *)D_0044AE50 + ((*D_0051CCE0) * 0x5C); flare = (SceneFlareTuple *)(q + ((*D_0051CD20) << 5) + 0x1C); }
    if (flare->list_index >= 0) {
        s32 flags;
        temp_v0_4 = register_priority_ordered_record(0x86000000u, D_00469898, NULL, &FUN_001f0a50, &FUN_001f0e20);
        flags = 0x2800;
        temp_s0_3 = (SceneFlarePayload *)(temp_v0_4 + 0x30);
        ((ScenePriorityPrefix *)temp_v0_4)->flags = flags;
        memset_001258f8(temp_s0_3, 0, 0x80u);
        temp_s0_3->image = get_resource_header_entry(*D_0051CD0C, 0x280);
        temp_s0_3->template = &D_0044A880[flare->list_index];
        {
            u8 *vu_ptr0 = (u8 *)temp_s0_3->v;
            /* VU0 macro code */
            asm volatile {
                sqc2 vf0, 0(vu_ptr0)
            }
        }
        temp_s0_3->v[2] = -1.0f;
    }
}
