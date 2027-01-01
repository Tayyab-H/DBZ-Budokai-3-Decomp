#include "m2c_prelude.h"
typedef struct BigSlot { void *file0,*file4,*file8; void *filec[2],*file14[2]; u8 pad1c[0x1c]; void *block38,*block3c; u8 pad40[0x2044]; void *block2084; u8 pad2088[0x58]; } BigSlot;
typedef struct FileD0 { void *file; u8 pad[0xcc]; } FileD0;
typedef struct FileB0 { void *file; u8 pad[0xac]; } FileB0;
typedef struct Transform30 { void *file; u32 pad4; void *record; u8 padc[0x24]; } Transform30;
typedef struct FileC { void *file; u8 pad[8]; } FileC;
typedef struct Task28 { u8 data[0x28]; } Task28;
extern BigSlot D_005ABA80[][4];
extern FileD0 D_005BC9E0[][2];
extern FileB0 D_005BC180[][2];
extern Transform30 D_005BC440[][3];
extern FileC D_005BC560[][48];
extern Task28 D_005BCD20[][4];
extern f32 D_005BCF38[],D_005BCF3C[];
extern void FUN_002ae810(void *);
extern void *memset_001258f8(void *,s32,u32);
extern void release_file_work_reference(void *);
extern void release_pool_block(void *);
extern void release_transform_record(void *);
extern void set_character_resource_file_mode(s32);
void FUN_002b06b0(s32 index) {
    BigSlot *big;
    s32 i;
    BigSlot *slot;
    s32 j;
    void *ref;
    Task28 *cp;
    FileB0 *b0;
    Transform30 *tr;
    FileC *fc;
    FileD0 *d0;
    Task28 *task;
    FileC *fp;
    Transform30 *tp;
    FileB0 *bp;
    FileD0 *dp;
    i = 0;
    big=D_005ABA80[index];
    slot=big;
    do {
        if(slot->file0) release_file_work_reference(slot->file0);
        if(slot->file4) release_file_work_reference(slot->file4);
        if(slot->file8) release_file_work_reference(slot->file8);
        j=0;
        do {
            ref=slot->filec[j];
            if(ref) release_file_work_reference(ref);
            ++j;
        } while(j<2);
        j=0;
        do {
            ref=slot->file14[j];
            if(ref) release_file_work_reference(ref);
            ++j;
        } while(j<2);
        if(slot->block38) release_pool_block(slot->block38);
        if(slot->block3c) release_pool_block(slot->block3c);
        if(slot->block2084) release_pool_block(slot->block2084);
        ++i;
        ++slot;
    } while(i<4);
    i=0;
    d0=D_005BC9E0[index];
    dp=d0;
    do {
        if(dp->file) release_file_work_reference(dp->file);
        ++i;
        ++dp;
    } while(i<2);
    i=0;
    b0=D_005BC180[index];
    bp=b0;
    do {
        if(bp->file) release_file_work_reference(bp->file);
        ++i;
        ++bp;
    } while(i<2);
    i=0;
    tr=D_005BC440[index];
    tp=tr;
    do {
        if(tp->file) release_file_work_reference(tp->file);
        if(tp->record) release_transform_record(tp->record);
        ++i;
        ++tp;
    } while(i<3);
    i=0;
    fc=D_005BC560[index];
    fp=fc;
    do {
        if(fp->file) release_file_work_reference(fp->file);
        ++i;
        ++fp;
    } while(i<48);
    i=0;
    task=D_005BCD20[index];
    cp=task;
    do {
        FUN_002ae810(cp);
        ++i;
        ++cp;
    } while(i<4);
    *D_005BCF38=2048.0f;
    *D_005BCF3C=2048.0f;
    memset_001258f8(big,0,0x8380);
    memset_001258f8(b0,0,0x160);
    memset_001258f8(tr,0,0x90);
    memset_001258f8(fc,0,0x240);
    memset_001258f8(d0,0,0x1a0);
    memset_001258f8(task,0,0xa0);
    set_character_resource_file_mode(0);
}
