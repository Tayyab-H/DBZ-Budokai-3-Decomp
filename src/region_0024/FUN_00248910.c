#include "m2c_prelude.h"
#include <stddef.h>
typedef struct Entry {
    u8 pad0[0x6A];s16 enter,stop,pause;
    u8 pad70[0xC];s32 resource;
    u8 pad80[4];f32 duration;
    u8 pad88[0x1A];s16 state;
    u8 padA4[4];s16 first,last;
    u8 padAC[0x24];
} Entry;
typedef struct ScriptTable {Entry *entries[2];s32 count[2];} ScriptTable;
typedef struct Cursor {u8 pad0[0x14];s32 mode;u8 pad18[0x12];s16 allowed;} Cursor;
typedef struct Bank {u8 prefix[0x10];Cursor cursor;u8 rest[0x480-0x10-sizeof(Cursor)];} Bank;
typedef struct Message {
    u8 pad0[0x50];s16 group;u8 pad52[8];s16 enter,pause;
    u8 pad5E[0xA];s32 index;u8 *actor;s32 resource;
    u8 pad74[0x10];f32 duration;u8 rest88[0x28];
} Message;
typedef char check[(sizeof(Entry)==0xD0&&sizeof(Bank)==0x480&&offsetof(Cursor,allowed)==0x2A&&sizeof(Message)==0xB0&&offsetof(Message,duration)==0x84)?1:-1];
extern ScriptTable *D_0046FE50;
extern Bank *D_0046FE4C;
extern void FUN_00212690(void *);
extern void FUN_00215040(s16,s16,s16);
extern void FUN_00215120(s16,s16,s16);
extern void FUN_00248640(s32,u8 *,s32);
extern void configure_character_animation_event(u8 *,s32,s32);
extern void *memset_001258f8(void *,s32,s32);
static inline s16 group_for_event(s32 action)
{
    s16 group;
    if(action>=0 && action<100) group=2;
    else if(action>=100 && action<200) group=0x400;
    else group=0x10;
    return group;
}
s32 FUN_00248910(s32 action,u8 *actor)
{
    s32 side;
    Cursor *cursor;
    Entry *row;
    s32 i;
    side=*(s32 *)(actor+0x1350);
    cursor=&D_0046FE4C[side].cursor;
    if(cursor->mode==-1) cursor->mode=*(s32 *)(actor+0xB70);
    for(i=0;i<D_0046FE50->count[side];i++) {
        row=D_0046FE50->entries[side];
        row+=i;
        { s16 state_id=row->state;
        if(state_id!=0) {
            if(((s64)((u64)(s64)state_id<<48)>>48)!=(s64)*(s32 *)(actor+0xBA4)) continue;
        } else {
            s32 state=*(s32 *)(actor+0xBA4);
            if(!(row->first<=state && row->last>=state)) continue;
        }
        }
        if(action==row->enter) {
            if(action==0x10 || action==0x30) {
                if(cursor->allowed<=0) continue;
                configure_character_animation_event(actor,1,0x38);
            }
            FUN_00248640(i,actor,action);
            if(row->resource>0) {
                Entry *live=D_0046FE50->entries[*(s32 *)(actor+0x1350)];
                Message msg;
                live+=i;
                memset_001258f8(&msg,0,0xB0);
                msg.group=group_for_event(action);
                { f32 duration=live->duration;
                  f32 zero=0.0f;
                  if(duration!=zero)msg.duration=duration;
                  else msg.duration=100.0f; }
                msg.actor=actor;
                msg.enter=live->stop;
                msg.pause=live->pause;
                msg.resource=live->resource;
                msg.index=i;
                FUN_00212690(&msg);
            }
        }
        if(action==row->stop) FUN_00215120((s16)side,group_for_event(action),(s16)action);
        if(action==row->pause) FUN_00215040((s16)side,group_for_event(action),(s16)action);
    }
    return 0;
}
