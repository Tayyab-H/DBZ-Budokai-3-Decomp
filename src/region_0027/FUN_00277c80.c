#include "m2c_prelude.h"
#include <stddef.h>

typedef struct RenderGraphSourceNode RenderGraphSourceNode;
typedef struct { float x, y, z, w; } StateVector;
typedef unsigned __int128 StateQuad;
typedef struct { StateQuad b, c; } PushedStatePair;
typedef struct { StateVector a; PushedStatePair pair; StateVector d, e; } PushedStateRecord;
typedef struct { StateQuad a, b; } DefaultStatePair;
typedef struct { StateVector d, e; } DefaultStateTail;
typedef struct { StateVector a; DefaultStatePair pair; DefaultStateTail tail; } DefaultStateRecord;
typedef struct {
    u8 opaque00[0x14];
    const RenderGraphSourceNode **sources;
} MenuRenderGraph;
typedef struct {
    u8 metadata[8];
    u8 saved_state[16];
    u8 tail[8];
} MenuSideRecord;
typedef struct {
    u8 opaque00[0x28];
    MenuRenderGraph *graph;
    u8 *resource;
    u8 opaque30[0x28];
    MenuSideRecord side0;
    MenuSideRecord side1;
    u8 opaque98[8];
    s32 clockA0;
    u8 opaqueA4[0x24];
    s32 actionC8;
    u8 opaqueCC[4];
    s32 clockD0;
    u8 opaqueD4[0x2C];
    s32 clock100;
    u8 opaque104[0x2C];
    s32 clock130;
    u8 opaque134[0x24];
    s32 graph_index;
    u8 opaque15C[4];
    s32 graph_clock;
    u8 opaque164[0x2C];
    s32 clock190;
} MenuScenePrefix;
typedef char side_check[offsetof(MenuScenePrefix, side1) == 0x78 ? 1 : -1];
typedef char graph_time_check[offsetof(MenuScenePrefix, graph_clock) == 0x160 ? 1 : -1];
typedef char clock190_check[offsetof(MenuScenePrefix, clock190) == 0x190 ? 1 : -1];

void FUN_00277310(void);
void FUN_00276dc0(s32 side, s32 mode);
void FUN_001ef730(u8 *roster);
s32 FUN_002e3ed0(void);
s32 FUN_0028dfc0(s32,s32,s32,s32,s32,s32,s32,void *,s32);
s32 FUN_00143f20(s32 route, s32 command, f32 gain);
s32 FUN_00143d60(s32 route, s32 command, s32 resource, s32 *optional);
void FUN_00277a90(u8 *task);
void FUN_00278b00(u8 *task);
void set_scene_runtime_mode_selection(s32 mode);
void *memcpy_00125740(void *out, const void *from, s32 size);
void build_and_dispatch_render_records_from_source_graph(const RenderGraphSourceNode *source, f32 value, s32 after_children);
void push_render_state_record(const PushedStateRecord *source);
void load_default_render_state_record(DefaultStateRecord *destination);
void pop_render_state_record(void);
void queue_zbuf_register_update(s32, s32);
void set_resource_translation_context(u8 *resource, s32 base);

extern u8 *D_0047080C;
#define ACTIVE_MENU_SCENE ((MenuScenePrefix *)D_0047080C)
extern s32 D_00470238;
extern f32 D_004703BC;
extern u8 *D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern f32 D_004E0614[];

typedef struct { struct { s8 first; s8 second; } pair[4]; } RosterBytePairs4;
typedef struct { struct { s8 first; s8 second; } pair[8]; } RosterPair10;
typedef struct { struct { s8 first; s8 second; } pair[8]; } RosterPair20;
typedef struct { struct { s8 first; s8 second; } pair[10]; } RosterPair68;
typedef struct { struct { s8 first; s8 second; } pair[6]; } RosterPairCCC;
typedef struct { struct { s16 first; s16 second; } pair[396]; } RosterPairA6;
typedef struct { struct { s32 first; s32 second; } pair[57]; } RosterPair6D8;
typedef struct { struct { s16 first; s16 second; } pair[267]; } RosterPair8A0;
typedef struct { struct { s32 first; s32 second; } pair[16]; } RosterPairCD8;
typedef struct { struct { s8 first; s8 second; } pair[304]; } RosterPairD41D;
typedef struct { s128 value[0xC6B]; } RosterVectorRegion;
typedef struct { f32 x; f32 y; f32 z; } RosterFloatTriplet;
typedef struct { u8 x; u8 y; u8 z; } RosterByteTriplet;
typedef struct { u8 x; u8 y; u8 z; } RosterFlagTriplet;
typedef struct SelectionRoster {
    RosterBytePairs4 entry0;
    s32 field08;
    s32 field0C;
    RosterPair10 field10;
    RosterPair20 field20;
    s128 field30;
    s128 field40;
    s32 field50;
    RosterFloatTriplet field54;
    s16 field60;
    s16 field62;
    s16 field64;
    s16 field66;
    RosterPair68 field68;
    s16 field7C;
    s16 field7E;
    s16 field80;
    s16 field82;
    s8 field84;
    s8 field85;
    u8 field86;
    u8 field87;
    u8 field88;
    s8 field89;
    s8 field8A;
    s8 field8B;
    s8 field8C;
    RosterByteTriplet field8D;
    s64 field90;
    s32 field98;
    s32 field9C;
    s8 fieldA0;
    RosterFlagTriplet fieldA1;
    u16 fieldA4;
    RosterPairA6 fieldA6;
    RosterPair6D8 field6D8;
    RosterPair8A0 field8A0;
    RosterPairCCC fieldCCC;
    RosterPairCD8 fieldCD8;
    RosterVectorRegion fieldD60;
    s64 fieldD410;
    s32 fieldD418;
    s8 fieldD41C;
    RosterPairD41D fieldD41D;
} SelectionRoster;
typedef char roster_size_check[sizeof(SelectionRoster) == 0xD680 ? 1 : -1];
typedef char roster_entry_offset[offsetof(SelectionRoster, entry0) == 0 ? 1 : -1];
typedef char roster_off_08[offsetof(SelectionRoster, field08) == 0x08 ? 1 : -1];
typedef char roster_off_0C[offsetof(SelectionRoster, field0C) == 0x0C ? 1 : -1];
typedef char roster_off_10[offsetof(SelectionRoster, field10) == 0x10 ? 1 : -1];
typedef char roster_off_20[offsetof(SelectionRoster, field20) == 0x20 ? 1 : -1];
typedef char roster_off_30[offsetof(SelectionRoster, field30) == 0x30 ? 1 : -1];
typedef char roster_off_40[offsetof(SelectionRoster, field40) == 0x40 ? 1 : -1];
typedef char roster_off_50[offsetof(SelectionRoster, field50) == 0x50 ? 1 : -1];
typedef char roster_off_54[offsetof(SelectionRoster, field54) == 0x54 ? 1 : -1];
typedef char roster_off_60[offsetof(SelectionRoster, field60) == 0x60 ? 1 : -1];
typedef char roster_off_62[offsetof(SelectionRoster, field62) == 0x62 ? 1 : -1];
typedef char roster_off_64[offsetof(SelectionRoster, field64) == 0x64 ? 1 : -1];
typedef char roster_off_66[offsetof(SelectionRoster, field66) == 0x66 ? 1 : -1];
typedef char roster_off_68[offsetof(SelectionRoster, field68) == 0x68 ? 1 : -1];
typedef char roster_off_7C[offsetof(SelectionRoster, field7C) == 0x7C ? 1 : -1];
typedef char roster_off_7E[offsetof(SelectionRoster, field7E) == 0x7E ? 1 : -1];
typedef char roster_off_80[offsetof(SelectionRoster, field80) == 0x80 ? 1 : -1];
typedef char roster_off_82[offsetof(SelectionRoster, field82) == 0x82 ? 1 : -1];
typedef char roster_off_84[offsetof(SelectionRoster, field84) == 0x84 ? 1 : -1];
typedef char roster_off_85[offsetof(SelectionRoster, field85) == 0x85 ? 1 : -1];
typedef char roster_off_86[offsetof(SelectionRoster, field86) == 0x86 ? 1 : -1];
typedef char roster_off_87[offsetof(SelectionRoster, field87) == 0x87 ? 1 : -1];
typedef char roster_off_88[offsetof(SelectionRoster, field88) == 0x88 ? 1 : -1];
typedef char roster_off_89[offsetof(SelectionRoster, field89) == 0x89 ? 1 : -1];
typedef char roster_off_8A[offsetof(SelectionRoster, field8A) == 0x8A ? 1 : -1];
typedef char roster_off_8B[offsetof(SelectionRoster, field8B) == 0x8B ? 1 : -1];
typedef char roster_off_8C[offsetof(SelectionRoster, field8C) == 0x8C ? 1 : -1];
typedef char roster_off_8D[offsetof(SelectionRoster, field8D) == 0x8D ? 1 : -1];
typedef char roster_off_90[offsetof(SelectionRoster, field90) == 0x90 ? 1 : -1];
typedef char roster_off_98[offsetof(SelectionRoster, field98) == 0x98 ? 1 : -1];
typedef char roster_off_9C[offsetof(SelectionRoster, field9C) == 0x9C ? 1 : -1];
typedef char roster_off_A0[offsetof(SelectionRoster, fieldA0) == 0xA0 ? 1 : -1];
typedef char roster_off_A1[offsetof(SelectionRoster, fieldA1) == 0xA1 ? 1 : -1];
typedef char roster_off_A4[offsetof(SelectionRoster, fieldA4) == 0xA4 ? 1 : -1];
typedef char roster_off_A6[offsetof(SelectionRoster, fieldA6) == 0xA6 ? 1 : -1];
typedef char roster_off_6D8[offsetof(SelectionRoster, field6D8) == 0x6D8 ? 1 : -1];
typedef char roster_off_8A0[offsetof(SelectionRoster, field8A0) == 0x8A0 ? 1 : -1];
typedef char roster_off_CCC[offsetof(SelectionRoster, fieldCCC) == 0xCCC ? 1 : -1];
typedef char roster_off_CD8[offsetof(SelectionRoster, fieldCD8) == 0xCD8 ? 1 : -1];
typedef char roster_off_D60[offsetof(SelectionRoster, fieldD60) == 0xD60 ? 1 : -1];
typedef char roster_off_D410[offsetof(SelectionRoster, fieldD410) == 0xD410 ? 1 : -1];
typedef char roster_off_D418[offsetof(SelectionRoster, fieldD418) == 0xD418 ? 1 : -1];
typedef char roster_off_D41C[offsetof(SelectionRoster, fieldD41C) == 0xD41C ? 1 : -1];
typedef char roster_off_D41D[offsetof(SelectionRoster, fieldD41D) == 0xD41D ? 1 : -1];

/* Two 16-byte-aligned retail roster records. The destination owner has the
 * same two records at +0x280, after its fixed header. */
extern SelectionRoster D_0058F680[2];

#define ADVANCE(clock) ((clock) = (s32)((u32)(clock) + 1u))

void FUN_00277c80(u8 *task)
{
    MenuSideRecord *left;
    MenuSideRecord *right;
    u8 save[16];
    MenuRenderGraph *graph;
    u8 *resource;
    void (*callback)(u8 *);
    s32 mode;

    ADVANCE(ACTIVE_MENU_SCENE->clockA0);
    ADVANCE(ACTIVE_MENU_SCENE->clock100);
    ADVANCE(ACTIVE_MENU_SCENE->clock130);
    ADVANCE(ACTIVE_MENU_SCENE->clock190);
    ADVANCE(ACTIVE_MENU_SCENE->clockD0);
    FUN_00277310();
    ADVANCE(ACTIVE_MENU_SCENE->graph_clock);
    resource = ACTIVE_MENU_SCENE->resource;
    D_00470704 = resource;
    D_0047070C = 0x11401400;
    D_00470708 = 0;
    set_resource_translation_context(resource, 0x11401400);
    D_00470238 = 0;
    queue_zbuf_register_update(0, 1);
    graph = ACTIVE_MENU_SCENE->graph;
    push_render_state_record(0);
    load_default_render_state_record(0);
    build_and_dispatch_render_records_from_source_graph(graph->sources[ACTIVE_MENU_SCENE->graph_index],
        (f32)ACTIVE_MENU_SCENE->graph_clock * D_004703BC, 1);
    pop_render_state_record();
    queue_zbuf_register_update(0, 0);

    mode = FUN_002e3ed0();
    switch (mode) {
    case 4:
        left = &ACTIVE_MENU_SCENE->side0;
        right = &ACTIVE_MENU_SCENE->side1;
        memcpy_00125740(save, left->saved_state, sizeof(save));
        memcpy_00125740(left->saved_state, right->saved_state, sizeof(save));
        memcpy_00125740(right->saved_state, save, sizeof(save));
        {
            MenuScenePrefix *scene = ACTIVE_MENU_SCENE;
            scene->actionC8 = 8;
            scene->clockD0 = 0;
        }
        FUN_00143f20(0, 0, *D_004E0614);
        if (!(*D_004E0614 <= 0.0f)) {
            FUN_00143d60(0, 0, 0x13, 0);
        }
        *(void (**)(u8 *))(task + 0x1C) = FUN_00277a90 == 0 ? 0 : FUN_00277a90;
        goto update_mode;
    case 5:
    case 3:
        set_scene_runtime_mode_selection(1);
        *(void (**)(u8 *))(task + 0x1C) = FUN_00278b00 == 0 ? 0 : FUN_00278b00;
        goto update_mode;
    case 6: {
        s32 var_s2 = 0;
        s32 var_s1 = 0;
        SelectionRoster *var_s0 = D_0058F680;
        do {
            SelectionRoster *dst = (SelectionRoster *)(D_0047080C + var_s1 + 0x280);
            dst->entry0 = var_s0->entry0;
            dst->field08 = var_s0->field08;
            dst->field0C = var_s0->field0C;
            dst->field10 = var_s0->field10;
            dst->field20 = var_s0->field20;
            dst->field30 = var_s0->field30;
            dst->field40 = var_s0->field40;
            dst->field50 = var_s0->field50;
            dst->field54 = var_s0->field54;
            dst->field60 = var_s0->field60;
            dst->field62 = var_s0->field62;
            dst->field64 = var_s0->field64;
            dst->field66 = var_s0->field66;
            dst->field68 = var_s0->field68;
            dst->field7C = var_s0->field7C;
            dst->field7E = var_s0->field7E;
            dst->field80 = var_s0->field80;
            dst->field82 = var_s0->field82;
            dst->field84 = var_s0->field84;
            dst->field85 = var_s0->field85;
            dst->field86 = var_s0->field86;
            dst->field87 = var_s0->field87;
            dst->field88 = var_s0->field88;
            dst->field89 = var_s0->field89;
            dst->field8A = var_s0->field8A;
            dst->field8B = var_s0->field8B;
            dst->field8C = var_s0->field8C;
            dst->field8D = var_s0->field8D;
            dst->field90 = var_s0->field90;
            dst->field98 = var_s0->field98;
            dst->field9C = var_s0->field9C;
            dst->fieldA0 = var_s0->fieldA0;
            dst->fieldA1 = var_s0->fieldA1;
            dst->fieldA4 = var_s0->fieldA4;
            dst->fieldA6 = var_s0->fieldA6;
            dst->field6D8 = var_s0->field6D8;
            dst->field8A0 = var_s0->field8A0;
            dst->fieldCCC = var_s0->fieldCCC;
            dst->fieldCD8 = var_s0->fieldCD8;
            dst->fieldD60 = var_s0->fieldD60;
            dst->fieldD410 = var_s0->fieldD410;
            dst->fieldD418 = var_s0->fieldD418;
            dst->fieldD41C = var_s0->fieldD41C;
            dst->fieldD41D = var_s0->fieldD41D;
            FUN_00276dc0(var_s2, 1);
            FUN_001ef730(D_0047080C + var_s1 + 0x280);
            var_s1 += sizeof(SelectionRoster);
            ++var_s0;
            var_s2 += 1;
        } while (var_s2 < 2);
        return;
    }
    default:
        return;
    }
update_mode:
    {
        MenuScenePrefix *scene = ACTIVE_MENU_SCENE;
        scene->graph_index = 4;
        scene->graph_clock = 0;
    }
    FUN_0028dfc0(6, 0, 0, 0, 0, 0, 0, 0, 0x1F);
}
