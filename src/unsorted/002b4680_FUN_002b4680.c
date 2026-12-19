#include "m2c_prelude.h"

typedef struct { s32 word[9]; } PacketIDs;
typedef struct {
    u8 pad00[0xC];
    s32 phase;
    u8 pad10[4];
    s32 cycle_flags;
    u8 pad18[8];
    s32 period;
    u8 pad24[8];
    s32 substituted_ids[35];
    PacketIDs ids;
    u8 padDC[4];
    s32 animation_tick;
    u8 padE4[0x9C];
} RenderPacketState;
typedef struct {
    u8 pad00[0x1C];
    void **animations;
} RenderPacketBank;
typedef struct {
    u8 pad00[0x10];
    RenderPacketBank *bank;
    u8 pad14[0x34];
    RenderPacketState state;
} RenderPacket;
extern RenderPacket *D_00470900;

typedef struct RenderTask RenderTask;
struct RenderTask {
    u8 pad00[0x1C];
    void (*callback)(RenderTask *);
    u8 pad20[0x10];
    s32 packet_index;
};
typedef struct {
    u8 pad00[8];
    u8 packed_period;
    u8 pad09[31];
} PacketItem;
extern f32 D_004703BC;
extern PacketItem D_004E0660[];
extern s32 query_render_animation_mask(void *, f32);
extern void FUN_002b3d40(RenderTask *);
extern void FUN_002b3d90(RenderTask *);

void FUN_002b4680(RenderTask *task)
{
    RenderPacket *packets = D_00470900;
    RenderPacketState *state = &packets[task->packet_index].state;
    f32 frame = (f32)state->animation_tick * D_004703BC;
    if (query_render_animation_mask(packets->bank->animations[state->ids.word[8]], frame) == 0xFF) {
        s32 *cursor = state->ids.word;
        s32 sum = 0;
        s32 i = 0;
        s32 count = state->ids.word[0];
        if (0 < count) {
            do {
                if (i >= 8)
                    break;
                {
                s32 item = cursor[1];
                ++i;
                ++cursor;
                sum += D_004E0660[item].packed_period & 7;
                }
            } while (i < count);
        }
        if (sum < 7)
            state->period = sum + 1;
        else
            state->period = 7;
        if (state->cycle_flags) {
            state->phase = 4;
            task->callback = FUN_002b3d40 == 0 ? 0 : FUN_002b3d40;
        } else {
            state->phase = 5;
            task->callback = FUN_002b3d90 == 0 ? 0 : FUN_002b3d90;
        }
    }
}