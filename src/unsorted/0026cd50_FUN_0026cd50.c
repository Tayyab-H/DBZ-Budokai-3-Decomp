#include "m2c_prelude.h"

void FUN_0026b770(void);
void FUN_0026b880(void);
s32 query_render_animation_mask(s32, f32);
void set_audio_route_gain(s32, f32);
void set_audio_route_state(s32, s32);
s32 request_audio_resource_on_route(s32, u32, s32);
extern const u32 D_00452EC4[];
extern const u32 D_00452EC8[];
extern const u32 D_00452ECC[];
extern const u32 D_00452ED0[];
extern f32 D_004703BC;
extern u8 *D_004707E0;
extern f32 D_004E0618[];
extern void FUN_0026bd50(u8 *);

void FUN_0026cd50(u8 *arg0)
{
    u8 *task_state;
    u8 *global;
    s32 mask;
    u32 resource;
    void (*callback)(u8 *);

    task_state = arg0 + 0x30;
    FUN_0026b770();
    FUN_0026b880();
    mask = -1;
    mask &= query_render_animation_mask(*((s32 *) ((*((u8 **) ((*((u8 **) (D_004707E0 + 0x24))) + 0x1C))) + ((*((s32 *) (D_004707E0 + 0xF0))) * 4))), ((f32) (*((s32 *) (D_004707E0 + 0xF8)))) * D_004703BC);
    if (mask == 0xFF)
    {
        global = D_004707E0;
        switch (*((s32 *) (global + 0x50)))
        {
        case 0:
            *((s32 *) (global + 0x1C0)) = 1;
            {
                u8 *state = D_004707E0 + 0x188;
                *((s32 *) (state + 8)) = 1;
                *((s32 *) state) = 0;
            }
            resource = *D_00452EC4;
            set_audio_route_gain(1, *D_004E0618);
            set_audio_route_state(1, 0);
            request_audio_resource_on_route(1, resource | 0x20000U, 0);
            break;
        case 1:
            *((s32 *) (global + 0x1C0)) = 2;
            {
                u8 *state = D_004707E0 + 0x188;
                *((s32 *) (state + 8)) = 2;
                *((s32 *) state) = 0;
            }
            resource = *D_00452EC8;
            set_audio_route_gain(1, *D_004E0618);
            set_audio_route_state(1, 0);
            request_audio_resource_on_route(1, resource | 0x20000U, 0);
            break;
        case 2:
            *((s32 *) (global + 0x1C0)) = 3;
            {
                u8 *state = D_004707E0 + 0x188;
                *((s32 *) (state + 8)) = 3;
                *((s32 *) state) = 0;
            }
            resource = *D_00452ECC;
            set_audio_route_gain(1, *D_004E0618);
            set_audio_route_state(1, 0);
            request_audio_resource_on_route(1, resource | 0x20000U, 0);
            break;
        case 3:
            *((s32 *) (global + 0x1C0)) = 4;
            {
                u8 *state = D_004707E0 + 0x188;
                *((s32 *) (state + 8)) = 4;
                *((s32 *) state) = 0;
            }
            resource = *D_00452ED0;
            set_audio_route_gain(1, *D_004E0618);
            set_audio_route_state(1, 0);
            request_audio_resource_on_route(1, resource | 0x20000U, 0);
            break;
        }
        *((s32 *) task_state) = 0;
        *((s32 *) (task_state + 8)) = *((s32 *) (D_004707E0 + 0x50));
        *((s32 *) (task_state + 0xC)) = 4;
        if (FUN_0026bd50 == 0)
            callback = 0;
        else
            callback = FUN_0026bd50;
        *((void (**)(u8 *)) (arg0 + 0x1C)) = callback;
    }
}
