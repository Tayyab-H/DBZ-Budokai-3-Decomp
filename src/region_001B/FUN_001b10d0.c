#include "m2c_prelude.h"
typedef struct {s32 id[35];} IdTable;
extern const IdTable D_00431250;
extern void FUN_001abf10(void *);
extern void FUN_001af100(s32);
extern s32 FUN_00218990(s32);
extern s32 FUN_00218a60(s32,s32);
extern s32 FUN_00218b60(s32,s32);
extern u32 advance_pseudorandom_state(s32);
extern void apply_character_action_transition_rules(u8 *);
extern void *memcpy_00125740(void *,const void *,u32);
extern void *memset_001258f8(void *,s32,u32);
extern void set_global_flag_004705F8(void);
extern s16 D_00447490[];
extern u8 D_00447492[];
extern u8 *D_00470570;
extern u8 D_00495B70[],D_004B4B40[];
extern s8 D_004B4B57[],D_004B4B58[];
#define H(p,o) (*(s16 *)((p)+(o)))
#define I(p,o) (*(s32 *)((p)+(o)))
void FUN_001b10d0(const void *source,u8 mode) {
    IdTable table;
    s32 i;
    u8 *scene;
    u8 *out;
    u8 *config;
    u8 *current_entry;
    s32 *check;
    u8 *entry;
    u8 *cursor;
    unsigned int initial_index;
    if(!D_00470570) D_00470570=D_00495B70;
    scene=D_00470570;
    memset_001258f8(scene,0,0x8ac0);
    memcpy_00125740(scene+0x690,source,0x180);
    initial_index = 0;
    *((u8 *) (0x8ab6 + scene)) = mode;
    i = initial_index;
    config=D_004B4B40;
    cursor = (current_entry = scene);
    do {
        memcpy_00125740(current_entry + 0x88b0, config + 0x2ba88, 8);
        ++i;
        {s8 value = (int) (*((s8 *) (config + 0x2ba87)));
        current_entry += 8;
        config+=10;
        H(cursor,0x88d0)=value;}
        cursor+=2;
    } while(i<4);
    switch(H(scene,0x7e2)) {
    case 2: H(scene,0x7e6)=(s8)FUN_00218a60(D_004B4B57[0],D_004B4B58[0]);break;
    case 1: case 3: case 5: H(scene,0x7e6)=(s8)FUN_00218b60(H(scene,0x7e4),0);break;
    case 4: H(scene,0x7e6)=(s8)FUN_00218990(*(s8 *)(scene+0x8ab6));break;
    }
    if(I(scene,0x7ec)>0) I(scene,0x7ec)*=60;
    if(H(scene,0x7e2)==5) FUN_001abf10(scene+0x690);
    FUN_001af100(0);
    table=D_00431250;
    i=0;
    if(i<I(scene,0x88d8)) {
        cursor=scene;
        do {
            entry=cursor+0x6a0;
            current_entry = entry;
            if ((*((s16 *) (current_entry + 0x10))) < 0) H(entry,0x10)=advance_pseudorandom_state(0x20)%105u;
            check=table.id;
            if(*check!=-1) {
                s32 key=H(entry,0x10);
                do {
                    if(key==*check) {
                        H(entry,0x10)=0;
                        H(entry,0x34)=D_00447490[0];
                        memcpy_00125740(entry+0x36,D_00447492,0xe);
                        break;
                    }
                    ++check;
                } while(*check!=-1);
            }
            cursor += 0x50;
            ++i;
        } while(i<I(scene,0x88d8));
    }
    i=0;
    if(i<I(scene,0x88d8)) {
        cursor=scene;
        do {
            apply_character_action_transition_rules(cursor+0x6a0);
            ++i;
            cursor+=0x50;
        } while(i<I(scene,0x88d8));
    }
    set_global_flag_004705F8();
}
