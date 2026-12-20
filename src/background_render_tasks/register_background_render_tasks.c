/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/battle/btb_main.c;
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
#ifndef BATTLE_STAGE_H
#define BATTLE_STAGE_H
#ifndef BATTLE_BATTLE_H
#define BATTLE_BATTLE_H
#endif
typedef struct StageArea {
      s32 model;        
      s32 fog;          
      s32 unk08;
      s32 unk0C;
      u8 unk10[0x10];
} StageArea;
typedef struct StageInfo {
      u8 unk00[0x14];
      s32 unk14;
      s32 startArea;    
      StageArea area[2];
} StageInfo;
typedef struct StageSlot {
      u8 unk00[0xE];
      s16 unk0E;
} StageSlot;
typedef struct StageResInfo {
      u8 unk00[0x20];
      s32 unk20;
} StageResInfo;
typedef struct StageRes {
      StageResInfo *info;    
      s32 count;
      struct {
        s32 unk00;
        s32 unk04;
    } ent[1];
} StageRes;
typedef struct StageObj {
      void *src;
      StageRes *res;
      void **unk08;
      void **unk0C;
      void *unk10;
      u8 unk14[0xC];
} StageObj;
typedef struct StageGroup {
      s32 index;
      struct StageGroupSrc *src;
      s32 count;
      StageObj *objs;
      u8 unk10[0x14];
} StageGroup;
typedef struct StageLinkA {
      u8 unk00[0x10];
      StageResInfo *key;
      StageRes *ref;
      StageObj *obj;
      u8 unk1C[4];
} StageLinkA;
typedef struct StageLinkB {
      u8 unk00[0x1C];
      StageResInfo *key;
      StageRes *ref;
      StageObj *obj;
      u8 unk28[8];
} StageLinkB;
typedef struct StageGroupSrc {
      u8 unk00[0x90];
      s32 count;
      s32 nlinkA;
      s32 nlinkB;
      s32 nlinkC;
      s32 nlinkD;
      u8 unkA4[4];
      void **objs;
      StageLinkA *linkA;
      StageLinkB *linkB;
      StageLinkA *linkC;
      StageLinkB *linkD;
      u8 unkBC[0xD8 - 0xBC];
      s32 *unkD8;
} StageGroupSrc;
typedef struct StageHeader {
      s32 unk00;
      s32 ngroups;
      s32 nobjs;
      s32 nlinkA;
      s32 nlinkB;
      u8 unk14[0x20 - 0x14];
      StageGroupSrc **groups;
      void **objs;
      StageLinkA *linkA;
      StageLinkB *linkB;
} StageHeader;
typedef struct StageWork {
      s32 stage;        
      s32 unk04;
      s32 unk08;
      s32 unk0C;
      s32 unk10;
      s32 *unk14;
      s32 unk18;
      void *data;       
      StageHeader *hdr;  
      void *unk24;
      void *unk28;
      void *unk2C;
      void *unk30;
      StageGroup *groups;
      s32 nobjs;
      StageObj *objs;
      s32 area;         
      f32 unk44;
      s32 unk48;
      s32 flags;
      s16 unk50[4];
      StageSlot slot[4];
      u8 unk98[0x9E - 0x98];
      u16 unk9E;
      u8 unkA0[0xA4 - 0xA0];
      s32 unkA4[7];
} StageWork;
extern StageWork D_0051CCE0;
extern StageInfo D_0044AE50[];
#endif
void func_001F9660(void);
void background_draw_callback(void);
void background_post_draw_callback(void);
void background_translucent_draw_callback(void);
void background_screen_effect_callback(void);
void background_after_draw_callback(void);
void background_main_callback(void);
void register_background_render_tasks(void);
typedef void (*BtbSlotFn)(s32, void *, s32, s32);
extern char D_004698E8[];
extern char D_004698F8[];
extern char D_00469900[];
extern char D_00469910[];
extern char D_00469920[];
extern char D_00469930[];
extern char D_00469940[];
extern void *register_tcb(void (*update)(void), void (*kill_0010aa38)(void), s32 prio, s32, s32, char *name);
extern void initialize_callback_record_registry(void);
extern void func_002CF8F0(void);
extern void func_001F7FA0(void);
void register_background_render_tasks(void) {
    if (D_0051CCE0.unkA4[0] == 0) {
        D_0051CCE0.unkA4[0] = (s32)register_tcb(func_001F9660, 0, 0x3100, 0x200, 0x4000004, D_004698E8);
    }
    if (D_0051CCE0.unkA4[1] == 0) {
        D_0051CCE0.unkA4[1] = (s32)register_tcb(background_draw_callback, 0, 0x3200, 0x200, 0x4000004, D_004698F8);
    }
    if (D_0051CCE0.unkA4[3] == 0) {
        D_0051CCE0.unkA4[3] = (s32)register_tcb(background_post_draw_callback, 0, 0x3300, 0x200, 0x4000004, D_00469900);
    }
    if (D_0051CCE0.unkA4[2] == 0) {
        D_0051CCE0.unkA4[2] = (s32)register_tcb(background_translucent_draw_callback, 0, 0x3600, 0x200, 0x4000004, D_00469910);
    }
    if (D_0051CCE0.unkA4[4] == 0) {
        D_0051CCE0.unkA4[4] = (s32)register_tcb(background_screen_effect_callback, 0, 0x3800, 0x200, 0x4000004, D_00469920);
    }
    if (D_0051CCE0.unkA4[5] == 0) {
        D_0051CCE0.unkA4[5] = (s32)register_tcb(background_after_draw_callback, 0, 0x3800, 0x200, 0x4000004, D_00469930);
    }
    if (D_0051CCE0.unkA4[6] == 0) {
        D_0051CCE0.unkA4[6] = (s32)register_tcb(background_main_callback, 0, 0x5700, 0x200, 0x4000002, D_00469940);
    }
    initialize_callback_record_registry();
    D_0051CCE0.area = D_0044AE50[D_0051CCE0.stage].startArea;
    D_0051CCE0.unk48 = 1;
    D_0051CCE0.flags &= ~1;
    D_0051CCE0.flags |= 1;
    D_0051CCE0.flags &= ~0x20;
    D_0051CCE0.flags |= 0x20;
    D_0051CCE0.flags &= ~2;
    D_0051CCE0.flags |= 2;
    D_0051CCE0.flags &= ~8;
    D_0051CCE0.flags |= 8;
    func_002CF8F0();
    D_0051CCE0.flags &= ~0x40;
    D_0051CCE0.flags |= 0x40;
    func_001F7FA0();
}
