#include "m2c_prelude.h"

typedef struct FileRequest FileRequest;
typedef struct tcb_record tcb_record;
typedef void (*BootCallback)(tcb_record *);
struct tcb_record {
    u8 header[0x1c];
    BootCallback frame_callback;
};
extern const char D_00469700[], D_00469720[], D_00469740[];
extern const char D_00469758[], D_00469768[];
extern u8 D_004E0640[], D_004B4B40[], D_004B4B41[], D_004B4B66[], D_004B4BB0[];
extern void *D_004705E0, *D_004705E4, *D_004705E8, *D_004705EC;
extern tcb_record *D_004705F0, *D_004705F4;
extern s32 D_004705F8, D_004705FC, D_00470600, D_00470604;
extern f32 D_004703BC;
extern f32 D_0051D9A8[], D_0051D9AC[];
extern FileRequest *queue_file_category_path(s32, const char *, u32);
extern void *queue_file_read_by_id(u32, void *, s32);
extern tcb_record *register_tcb(BootCallback, BootCallback, u32, u32, u32, const char *);
extern void initialize_runtime_context(void *);
extern void initialize_fade_controller(void);
extern void initialize_transform_record_pool(void);
extern void FUN_001ea1b0(void);
extern void initialize_tcb_callback_slot_pool(s32, s32, s32, s32, s32, s32, s32);
extern s32 FUN_0020a230(void);
extern void allocate_render_graph_pools(s32, s32, s32, s32);
extern void initialize_character_motion_scale_tables(void);
extern void thunk_FUN_002e0d40(void);
extern void FUN_002ea000(void);
extern void FUN_001ef090(void);
extern void FUN_001ef0d0(void);
extern void continue_game_mode_dispatch_after_2e84e0(u8 *);

void FUN_001f0860(u32 arg0, u32 arg1)
{
    tcb_record *system_task;
    f32 scale;

    queue_file_category_path(0, D_00469700, 1);
    queue_file_category_path(1, D_00469720, 1);
    queue_file_category_path(2, D_00469740, 0);
    D_004705E0 = queue_file_read_by_id(0x10004, D_004E0640, 0);
    D_004705E4 = queue_file_read_by_id(0xf62, 0, 0);
    D_004705E8 = queue_file_read_by_id(0xf63, 0, 0);
    D_004705EC = queue_file_read_by_id(0xf64, 0, 0);

    D_004705F8 = 0;
    D_004705FC = 0;
    /* Reset both pending modes before installing the system task. */
    D_004705F0 = register_tcb((BootCallback)FUN_001ef090, (D_00470604 = -1, (BootCallback)0),
                                (D_00470600 = -1, 0), 0, 1, D_00469758);

    initialize_runtime_context(D_004B4B40);
    initialize_fade_controller();
    initialize_transform_record_pool();
    FUN_001ea1b0();
    initialize_tcb_callback_slot_pool(2, 0x20, 0x80, 0x80, 0x80, 0x100, 1);
    FUN_0020a230();

    scale = D_004703BC;
    *D_0051D9A8 = scale;
    *D_0051D9AC = scale / 60.0f;
    D_004705F4 = register_tcb((BootCallback)FUN_001ef0d0, 0, 0xfff0, 1, 0, D_00469768);
    allocate_render_graph_pools(0x200, 0x200, 0x20, 0x200);
    initialize_character_motion_scale_tables();

    *D_004B4B66 = 1;
    thunk_FUN_002e0d40();
    *D_004B4BB0 = 0;
    FUN_002ea000();
    system_task = D_004705F0;
    *D_004B4B40 = 0;
    *D_004B4B41 = 0;
    D_004705F8 = 0;
    *D_004B4B66 = 0;
    system_task->frame_callback =
        continue_game_mode_dispatch_after_2e84e0 == 0 ? 0 : (BootCallback)continue_game_mode_dispatch_after_2e84e0;
}
