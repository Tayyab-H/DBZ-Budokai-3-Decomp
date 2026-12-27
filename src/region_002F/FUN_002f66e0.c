#include "m2c_prelude.h"
void FUN_002f66e0(u8 *record){
    u8 saved[23];
    s64 count=2; u64 seed; s64 total=23; s64 offset,i,rotation;
    seed=(u64)record[3] | (((u64)record[2]<<8 & 0xFF00ULL) | (((u64)record[0]<<24 & 0xFF000000ULL) | ((u64)record[1]<<16 & 0xFF0000ULL)));
    do{
        offset=total-count+4;
        for(i=0;i<count;++i){
            saved[(s32)i]=record[(s32)(i+offset)];
            record[(s32)(i+offset)]=0;
        }
        rotation=(s64)(seed%(u64)count);
        for(i=0;i<count;++i){
            if(rotation+i>=count)record[(s32)(offset+i)]=saved[(s32)(rotation+i-count)];
            else record[(s32)(offset+i)]=saved[(s32)(rotation+i)];
        }
        ++count;
    }while(count<=total);
}
