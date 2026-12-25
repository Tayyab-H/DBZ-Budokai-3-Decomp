#include "m2c_prelude.h"

typedef struct tcb_record MenuTask;
#include "ordered_resource_record.h"
extern OrderedResourceRecord *create_ordered_resource_record_with_children(OrderedResourceDescriptorRoot *,u32,s32);
extern s32 dispatch_registered_resource_format(u8 *);
extern MenuTask *register_tcb(void (*)(MenuTask *),void (*)(MenuTask *),u32,u32,u32,const char *);
extern const char D_0046B790[];
extern u8 **D_00470820;
extern void FUN_002832e0(MenuTask *);
extern void FUN_00283710(MenuTask *);

void FUN_00283a00(u8 *arg0)
{
  void (*callback)(MenuTask *);
  s32 temp_a0;
  s32 var_a3;
  s32 var_s0;
  s32 var_s2;
  s32 var_s1;
  s32 var_v1;
  u8 **var_a2;
  u8 *temp_v1;
  u8 *temp_v1_2;
  var_a3 = 0;
  var_s2 = 0;
  var_a2 = D_00470820;
  do {
    temp_v1=*var_a2;
    if(temp_v1!=0) {
      if(*(s16 *)(temp_v1+4)!=3) return;
      if(var_a3==4) var_s2=1;
    }
    ++var_a3;
    ++var_a2;
  } while(var_a3<5);
  var_s1 = 0;
  var_s0 = 0;
  do
  {
    temp_v1_2 = *(D_00470820 + var_s0);
    if (temp_v1_2 != ((void *) 0))
    {
      dispatch_registered_resource_format(*((u8 **) (temp_v1_2 + 0x54)));
    }
    var_s1 += 1;
    var_s0 += 1;
  }
  while (var_s1 < 5);
  *((s32 *) (((s8 *) D_00470820) + 0x30)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) D_00470820) + 0)))) + 0x54)));
  *((s32 *) (((s8 *) D_00470820) + 0x38)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) D_00470820) + 8)))) + 0x54)));
  *((s32 *) (((s8 *) D_00470820) + 0x34)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) D_00470820) + 4)))) + 0x54)));
  *((s32 *) (((s8 *) D_00470820) + 0x3C)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) D_00470820) + 0xC)))) + 0x54)));
  if (var_s2 != 0)
  {
    *((s32 *) (((s8 *) D_00470820) + 0x40)) = (s32) (*((s32 *) (((s8 *) (*((u8 **) (((s8 *) D_00470820) + 0x10)))) + 0x54)));
  }
  temp_a0 = *((s32 *) (((s8 *) D_00470820) + 0x48));
  switch (temp_a0)
  {
    case 0:
      *((s32 *) (((s8 *) D_00470820) + 0x48)) = 1;
      break;

    case 2:
      *((s32 *) (((s8 *) D_00470820) + 0x48)) = 3;
      break;

  }

  if (var_s2 != 0)
  {
    *((OrderedResourceRecord **) (((u8 *) D_00470820) + 0x44)) = create_ordered_resource_record_with_children(*((OrderedResourceDescriptorRoot **) (((u8 *)D_00470820) + 0x40)),0,0);
    *((MenuTask **) (((u8 *) D_00470820) + 0x2C)) = register_tcb(&FUN_00283710, 0, (*((s32 *) (((s8 *) D_00470820) + 0x4C))) - 0x10, 0x200, 1, D_0046B790);
    *((void (**)(MenuTask *))(arg0+0x1C)) = 0;
  }
  else
  {
    callback=FUN_002832e0;
    *((void (**)(MenuTask *))(arg0+0x1C)) = callback==0 ? 0 : callback;
  }
}
