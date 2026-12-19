#include "m2c_prelude.h"
#include "motion_object.h"
#include "vu_matrix_state.h"

typedef struct ResourceDrawSetup {
    u8 reserved00[0x2C];
    u32 flags;
    u8 reserved30[6];
    s16 state;
    u8 reserved38[0x18];
    MotionQuaternion rotation;
    MotionVector4 translation;
    u8 *first;
    u8 *second;
    u8 reserved78[0x88];
    s16 mode;
} ResourceDrawSetup;

typedef struct ResourceDrawBank {
    u8 reserved00[0x1A0];
    u8 *header;
} ResourceDrawBank;

extern u8 *D_0046FE44;
extern u8 *D_0046FE48;
extern s32 D_00470238;
extern void set_resource_translation_context(u8 *, s32);
extern void dispatch_descriptor_record_phase_callbacks(u8 *);

void FUN_002bdc50(void)
{
    ResourceDrawSetup *draw = (ResourceDrawSetup *)D_0046FE44;
    if (draw->mode == 1) {
        ResourceDrawBank *bank = (ResourceDrawBank *)D_0046FE48;
        if (!(draw->flags & 1u) && draw->state == 14) {
            u8 *record;
            save_vu_matrix_and_load_optional(0);
            apply_quaternion_transform_to_vu_matrix(&draw->rotation, &draw->translation);
            D_00470238 = 0;
            set_resource_translation_context(bank->header, 0x03003000);
            record = draw->first;
            if (record)
                dispatch_descriptor_record_phase_callbacks(record);
            record = draw->second;
            if (record)
                dispatch_descriptor_record_phase_callbacks(record);
            /* Original VU0 restoration of the saved matrix. */
            asm volatile {
                vmove.xyzw vf28, vf24
                vmove.xyzw vf29, vf25
                vmove.xyzw vf30, vf26
                vmove.xyzw vf31, vf27
            }
        }
    }
}
