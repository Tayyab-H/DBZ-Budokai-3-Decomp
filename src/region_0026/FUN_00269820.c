#include "m2c_prelude.h"

M2C_UNK FUN_00269730();
M2C_UNK FUN_002805b0();
M2C_UNK FUN_00280690();
M2C_UNK FUN_0028df20();
M2C_UNK FUN_0028dfc0(s32,s32,s32,s32,s32,s32,s32,s32,s64);
M2C_UNK FUN_002b6140();
s32 FUN_002c0630();
u8 *allocate_pool_block();
M2C_UNK memset_001258f8();
u8 *register_tcb(void (*)(),s32,s32,s32,s32,void *);
M2C_UNK request_audio_resource_on_route();
M2C_UNK set_audio_route_gain(s32, f32);
M2C_UNK set_audio_route_state();
M2C_UNK set_global_flag_004705F8();
extern M2C_UNK D_0046B430[];
extern M2C_UNK D_0046B420[];
extern u8 *D_004707DC;
extern f32 D_004E0610[];
extern void FUN_002695b0();

void FUN_00269820(s64 arg0, s8 arg1)
{
    u8 *temp_s1;
    u8 *temp_v0;
    u8 *temp_v0_2;
    temp_s1 = D_004707DC;
    set_global_flag_004705F8();
    FUN_002b6140();
    FUN_0028df20();
    FUN_0028dfc0(6,0,0,0,0,0,0,0,0x1F);
    if ((((s64)(arg0 << 0x30)) >> 0x30) == 1) {
        set_audio_route_gain(0,*D_004E0610);
        request_audio_resource_on_route(0,0x210A5,0);
        set_audio_route_state(0,0);
        FUN_00280690();
        FUN_002805b0(-1,-1);
        FUN_00269730();
    } else {
        temp_s1 = (*(u8 **)(temp_s1+0x10) = register_tcb(&FUN_002695b0,0,0x1001,8,2,D_0046B420));
        temp_s1 = (*(u8 **)(temp_s1+0x30) = allocate_pool_block(0x58,0,D_0046B430,0xC2));
        memset_001258f8(temp_s1,0,0x58);
        *(s32 *)(temp_s1+0x44) = FUN_002c0630(0x107FE,0x2000,0);
        *(s8 *)(temp_s1+0x53) = arg1;
    }
}
