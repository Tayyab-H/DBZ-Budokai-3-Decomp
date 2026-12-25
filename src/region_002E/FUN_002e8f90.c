#include "m2c_prelude.h"
typedef union { u128 q; u64 half[2]; } Block;
typedef struct {
    s16 present;
    s8 mode, profile;
    u8 reserved[12];
    Block first, second;
    u32 color;
    u32 pad34;
    u64 unlocked;
    u16 state;
} Roster;
extern s32 D_00470830, D_00470838[2];
extern u8 D_0058F680[], D_0058F710[], D_0058F724[];
extern void FUN_002e8c80(u8 *,s64,s64,u8 *);
extern void FUN_002e8830(u8 *,s64,s64,u8 *);
extern void FUN_002e8980(u8 *,s64,s64);
extern void FUN_002e8b40(u8 *,s64,s64);
extern void *memset_001258f8(void *,s32,u32);
void FUN_002e8f90(u8 *record, s64 modeRaw, s64 profileRaw, s64 sideRaw)
{
    Roster *out = (Roster *)record;
    s32 clear = 0;
    s16 mode = (s16)modeRaw;
    switch(mode){
    case 3: clear=1;
    case 2:
    case 4:{
        s32 current = (u64)sideRaw != 0;
        s16 other = current ^ 1;
        s16 use_other;
        if(D_00470830!=1) goto local_standard;
        if((D_00470838[(s16)current]&0x7fff)==4){
            FUN_002e8c80(record,modeRaw,profileRaw,D_0058F680+(s16)current*0xD680);
            break;
        }
        if(out->present==0) use_other=1;
        else if(out->mode==mode && out->profile==(s16)profileRaw) use_other=0;
        else use_other=1;
        if(!use_other) break;
        if((D_00470838[other]&0x7fff)==4){
            FUN_002e8c80(record,modeRaw,profileRaw,D_0058F680+other*0xD680);
            break;
        }
        local_standard:
        FUN_002e8b40(record,modeRaw,profileRaw);
        break;
    }
    case 6: {
        s16 profile = (s16)profileRaw;
        if(profile==3 || profile==0) goto card_special;
        if(profile==2) goto call_local;
        switch(profile){
        case 1: goto call_local;
        default: break;
        }
        break;
        call_local: FUN_002e8980(record,modeRaw,profileRaw);
        break;
        card_special: {
        s32 current = (u64)sideRaw != 0;
        s16 other = current ^ 1;
        s16 use_other;
        if(D_00470830!=1) goto local_special;
        if((D_00470838[(s16)current]&0x7fff)==4){
            FUN_002e8830(record,modeRaw,profileRaw,D_0058F680+(s16)current*0xD680);
            break;
        }
        if(out->present==0) use_other=1;
        else if(out->mode==mode && out->profile==profile) use_other=0;
        else use_other=1;
        if(!use_other) break;
        if((D_00470838[other]&0x7fff)==4){
            FUN_002e8830(record,modeRaw,profileRaw,D_0058F680+other*0xD680);
            break;
        }
        local_special:
        FUN_002e8980(record,modeRaw,profileRaw);
        }
        break;
    }
    case 0:{
        s32 offset=(s16)sideRaw * 0xD680;
        out->present=0;
        out->mode=0;
        out->profile=0;
        out->first.q=0;
        out->second.q=0;
        out->color=0;
        out->unlocked=*(u64 *)(D_0058F710+offset);
        out->state=*(u16 *)(D_0058F724+offset);
        break;
    }
    case 1: clear=1;
    case 5:
        FUN_002e8980(record,modeRaw,profileRaw);
        break;
    }
    if(clear) memset_001258f8(record+0x420,0,0x26);
}
