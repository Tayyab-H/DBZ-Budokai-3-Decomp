#include "m2c_prelude.h"
#include <stddef.h>
typedef struct {u64 mask;u8 pad8[2];u8 category,pad_b,weight,limit;u8 tail[0x1a];} Info;
typedef struct {s32 id,detail,value;s16 category,auxiliary;s32 flags;} UnlockRow;
typedef struct {u8 pad[0x50];s32 profile;u8 *owned;u8 pad58[0x1c];UnlockRow entries[16];} Scene;
typedef char check[(sizeof(Info)==0x28&&sizeof(UnlockRow)==0x14&&offsetof(Scene,entries)==0x74)?1:-1];
extern Info D_004E0660[];
extern u8 *D_00470808;
extern u8 D_0058F710[];
extern char D_0046B520[];
extern void *allocate_pool_block(u32,s32,const char*,s32);
extern void release_pool_block(void*);
extern u32 advance_pseudorandom_state(s32);
s32 FUN_00273330(s32 low,s32 high,s32 unrestricted)
{
 s32 j;
 UnlockRow *row;
 s32 *preferred;
 u32 preferred_total;
 u32 fallback_total;
 s32 i;
 s32 category;
 s32 *p;
 s32 *q;
 s32 weight;
 Scene *scene;
 u64 allowed;
 Info *info;
 u8 *owned;
 s32 result;
 s32 *weights;
 s32 random;
 s32 *fallback;
 preferred=allocate_pool_block(0x94c,0,D_0046B520,0x7e6);
 fallback=allocate_pool_block(0x94c,0,D_0046B520,0x7e7);
 scene=(Scene *)D_00470808;
 info=D_004E0660;
 owned=scene->owned;
 allowed=*(u64 *)(D_0058F710+scene->profile*0xd680);
 p=preferred;q=fallback;preferred_total=0;fallback_total=0;i=0;
 do {
   *p=0;*q=0;
   weight=info->weight;
   if(weight>0) {
      category=info->category;
      if((unrestricted || ((1u<<(category>>4))&high)) && info->limit && (info->mask&allowed)) {
      if((1u<<(category&3))&low){
        if(!unrestricted){
          j=0;
          row=((Scene*)D_00470808)->entries;
          do {if(row->id!=0x242&&row->detail==i)break;j++;row++;}while(j<16);
          if(j==16){
            *q=weight;fallback_total+=weight;
            if(*owned<info->limit){*p=weight;preferred_total+=weight;}
          }
        }else{
          *q=weight;fallback_total+=weight;
          if(*owned<info->limit){*p=weight;preferred_total+=weight;}
        }
      }
   }
   }
   i++;info++;owned++;p++;q++;
 }while(i<0x253);
 if(preferred_total){random=(s32)(advance_pseudorandom_state(0x20)%preferred_total);weights=preferred;}
 else if(fallback_total){random=(s32)(advance_pseudorandom_state(0x20)%fallback_total);weights=fallback;}
 else{release_pool_block(fallback);release_pool_block(preferred);return 0;}
 result=-1;
 while(random>=0){result++;random=(s32)((u32)random-(u32)*weights);weights++;}
 release_pool_block(fallback);release_pool_block(preferred);
 return result;
}
