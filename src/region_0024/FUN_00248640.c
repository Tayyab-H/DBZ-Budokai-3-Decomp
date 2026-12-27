#include "m2c_prelude.h"
typedef struct Entry {u8 pad0[0x10];f32 vec[4];u8 pad20[0x32];s16 w52,w54,w56,w58,w5A,w5C,w5E,w60,w62,w64;u8 pad66[6];s16 w6C,w6E,w70,w72,w74,w76;f32 f78;s32 word7C,word80;f32 f84;u8 pad88[0x1C];s32 wordA4;u8 padA8[4];s16 wAC,wAE,wB0,wB2;u8 padB4[0x1C];} Entry;
typedef struct {Entry *entries[2];s32 count[2];} ScriptTable;
typedef struct {u8 pad[0x1350];s32 side;} Actor;
typedef struct {u8 pad0[0x10];f32 vec[4];u8 pad20[0x30];s16 flags,selector,w54,w56,w58,w5A,w5C,w5E;Entry *entry;s32 event,index;Actor *actor;s32 word70;u8 pad74[4];s32 word78,word7C;f32 f80,f84;u8 pad88[8];s16 w90;u8 pad92[2];s16 w94,w96,w98,w9A;u8 pad9C[2];s16 w9E,wA0,wA2,wA4,wA6;u8 padA8[2];s16 wAA,wAC;u8 padAE[2];} ShotMessage;
typedef struct {u8 pad0[0x10];Actor *actor;s16 group,command;u8 tail[8];} ModeCommand;
typedef struct {u8 pad0[0x10];Actor *actor;u8 pad14[0x14];s16 lookup,resource,flags,effect;} AtrRequest;
extern ScriptTable *D_0046FE50;
extern u8 *D_0046FE4C,*D_00470570;
extern s32 FUN_0020f690(void);
extern void *memset_001258f8(void *,s32,u32);
extern void prepare_shot_resource_message(void *),dispatch_character_shot_resource_operation(s32,void *);
extern void FUN_0025bd40(ModeCommand *),process_atr_track_records(const AtrRequest *);
void FUN_00248640(s32 index,Actor *actor,s32 event) {
    ShotMessage message;
    ModeCommand command;
    AtrRequest atr;
    s32 side=actor->side;
    Entry *entry=D_0046FE50->entries[side];
    s32 send=0; entry+=index;
    if(entry->w70==5||entry->w70==6) {
        if(entry->w5E==0&&entry->w60!=0) send=1;
    } else if(entry->w5E!=0) send=1;
    if(send) {
        memset_001258f8(&message,0,0xB0);
        {s16 flags;if(event>=0&&event<100) flags=2;
        else if(event>=100&&event<200) flags=0x400;
        else flags=0x10;message.flags=flags;}
        message.entry=entry;
        message.selector=entry->w70;message.w54=entry->w72;message.w56=entry->w74;message.w58=entry->w76;
        message.vec[0]=entry->vec[0];message.vec[1]=entry->vec[1];message.vec[2]=entry->vec[2];message.vec[3]=entry->vec[3];
        message.w94=entry->w52;message.w96=entry->w54;message.w98=entry->w56;message.w9A=entry->w58;
        message.w9E=entry->w5A;message.wA0=entry->w5C;message.wA2=entry->w5E;message.wA4=entry->w60;message.wA6=entry->w62;message.wAA=entry->w64;
        message.actor=actor;message.w90=(s16)FUN_0020f690();message.f80=entry->f78;message.index=index;
        {s32 mode=D_00470570?*(s16 *)(D_00470570+0x8944):0;u8 *banks;
        if(mode&&(banks=D_0046FE4C,*(s16 *)(banks+0x914))) message.word78=*(s32 *)(banks+0x910);
        else message.word78=entry->word80;}
        message.event=event;message.word7C=entry->wordA4;message.f84=entry->f84;message.word70=entry->word7C;
        message.w5A=entry->w6C;message.w5C=entry->w6E;message.wAC=entry->wB0;message.w5E=entry->wB2;
        prepare_shot_resource_message(&message);dispatch_character_shot_resource_operation(entry->w70,&message);
    }
    if(entry->w64!=0) {command.actor=actor;command.group=entry->w5A;command.command=entry->w64;FUN_0025bd40(&command);}
    if(entry->wAE!=0) {memset_001258f8(&atr,0,0x30);atr.actor=actor;atr.lookup=entry->wAC;atr.resource=entry->wAE;atr.effect=2;process_atr_track_records(&atr);}
}


