#include "m2c_prelude.h"
typedef struct { s8 slot; u8 mode; s16 resource,parameter,next; } SelectCommand;
typedef struct { SelectCommand entries[9]; } SelectCommands;
typedef struct { u8 reserved00[0x40]; u8 *resource; } FileRequest;
extern const SelectCommands D_00453EC0;
extern u8 *D_004708B4;
extern u8 *D_005AA604[];
extern void release_file_request(void *,s32);
extern s32 dispatch_registered_resource_format(u8 *);
extern void FUN_0028ee90(void *,void *,void *,void *,const void *,s32,s32,s32);
extern void FUN_0028ebf0(u8 *,s32,const void *);
void FUN_00299390(void)
{
    SelectCommands commands;
    s32 i,offset; s32 node_offset; s32 enabled=1, end=-1;
    SelectCommand *out;
    s8 *flags;
    u8 *base;
    i=0; offset=0;
    do {
        base=D_004708B4+offset;
        if(*(FileRequest **)base!=0) {
            *(u8 **)(base+0x10)=(*(FileRequest **)base)->resource;
            (*(FileRequest **)(D_004708B4+offset))->resource=0;
            release_file_request(*(FileRequest **)(D_004708B4+offset),0);
            *(FileRequest **)(D_004708B4+offset)=0;
            dispatch_registered_resource_format(*(u8 **)(*(u8 **)(D_004708B4+offset+0x10)+0x50));
        }
        i++;offset+=4;
    } while(i<=3);
    *(u8 **)(D_004708B4+0x58)=*(u8 **)(*(u8 **)(D_004708B4+0x10)+0x50);
    *(u8 **)(D_004708B4+0x60)=*(u8 **)(*(u8 **)(D_004708B4+0x14)+0x50);
    *(u8 **)(D_004708B4+0x5c)=*(u8 **)(*(u8 **)(D_004708B4+0x18)+0x50);
    *(u8 **)(D_004708B4+0x64)=*(u8 **)(*(u8 **)(D_004708B4+0x1c)+0x50);
    D_004708B4[0x1bd]=enabled;
    out=commands.entries; *(&commands)=D_00453EC0;
    if(*(s8 *)(D_004708B4+0x1bc)!=end) out->parameter=enabled;
    out++;
    flags=(s8 *)(D_005AA604[0]+0x11e4);
    i=0;
    do {
        if(*(s8 *)(D_004708B4+0x1bc)==i) {
            out->slot=i+6;out->mode=enabled;out->resource=i+2;out->parameter=i+10;out->next=end;
            out++;
        } else if(*flags&(enabled<<i)) {
            out->slot=i+6;out->mode=enabled;out->resource=i+2;out->parameter=i+3;out->next=end;
            out++;
        }
        i++;
    } while(i<7);
    out->slot=end;
    base=D_004708B4;
    FUN_0028ee90(base+0x20,base+0x58,base+0x60,base+0x68,&commands,*(s32 *)(base+0x1c0),*(s32 *)(base+0x1c4),0x500000);
    i=0;node_offset=0;
    do {
        u8 *node;
        base=D_004708B4;
        node=*(u8 **)(base+node_offset+0x38);
        if(node && *(s8 *)(base+0x1bc)!=i) {
            FUN_0028ebf0(node,1,*(u8 **)(*(u8 **)(base+0x6c)+0x30)+0x20);
        }
        i++;node_offset+=4;
    } while(i<7);
}

