#include "m2c_prelude.h"
M2C_UNK FUN_001437e0();
M2C_UNK FUN_00144c00();
u8 *FUN_001a5130();
M2C_UNK dispatch_registered_resource_format();
M2C_UNK memset_001258f8();
u8 *register_tcb();
M2C_UNK release_file_request();
extern M2C_UNK D_001E9980[];
extern M2C_UNK D_00469690[];
extern s32 D_00470570;
extern u8 *D_004705D4;
void FUN_001e9ee0(void) {
 s32 config[16];
 u8 *slot;
 u8 *request;
 s32 resource;
 u8 *pair;
 u8 *tcb;
 s32 i;
 slot = (u8 *)(D_00470570 + 0x290);
 if (D_004705D4 == 0) {
  memset_001258f8(config, 0, 0x40);
  config[0]=0;
  config[1]=0x2D000;

  config[2]=0x55000;
  config[15]=0x2D000;
  config[3]=0xDC000;
  config[4]=0x147800;
  FUN_001437e0(config);
  FUN_00144c00(3,3,0x50A,0x50A,0,0);
  i=0;
  do {
   request=*(u8 **)(slot+0x30);
   if(request != 0) {
    *(u8 **)(slot+0x30)=*(u8 **)(request+0x40);
    resource=*(s32 *)(*(u8 **)(request+0x40)+0x50);
    dispatch_registered_resource_format(resource);
    pair=FUN_001a5130(resource,0);
    *(s32 *)(slot+0x10)=*(s32 *)(pair);
    *(s32 *)(slot+8)=*(s32 *)(pair+4);
    pair=FUN_001a5130(resource,1);
    *(s32 *)(slot+0xC)=*(s32 *)(pair);
    *(s32 *)(slot+4)=*(s32 *)(pair+4);
    pair=FUN_001a5130(resource,2);
    *(s32 *)(slot+0x28)=*(s32 *)(pair);
    *(s32 *)(slot+0x24)=*(s32 *)(pair+4);
    *(u8 **)(request+0x40)=0;
    release_file_request(request,0);
   }
   i++;
   slot+=0xCC;
  } while(i<4);
  tcb=register_tcb(D_001E9980,0,0x4000,0x20,0x80000000,D_00469690);
  *(s32 *)(tcb+0x30)=0;
  *(s32 *)(tcb+0x34)=0;
  *(s32 *)(tcb+0x38)=4;
  D_004705D4=tcb;
 }
}
