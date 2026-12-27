#include "m2c_prelude.h"

typedef struct {u8 pad[8];s32 count;u8 tail[4];} FrameRecord;
typedef struct {u8 pad[0x14];FrameRecord *frames;} ChannelResource;
typedef struct Channel {
    s32 unk0;
    ChannelResource *data;
    void *dest;
    s32 index;
    f32 time;
    f32 rate;
    s32 state;
    u8 pad[0x14];
} Channel;
typedef struct {s32 state,index,slot;} Params;
extern Channel D_005BC440[][3];
extern f32 D_004708F0[2];
extern s32 FUN_002ac9f0(u8 *,u8 *);
extern void dispatch_transform_channel_sample(void *, u8 *, s32, f32);

s32 FUN_002acbf0(u8 *arg0, u8 *arg1)
{
  FrameRecord *frames_after;
  Channel *channel;
  s32 state;
  s32 count;
  s32 *counter;
  s32 sum;
  s32 row;
  s32 slot;
  {
    s32 *owner=*(s32 **)arg0;
    const Params *params=*(const Params **)(arg1+0x2C);
    Channel (*bank)[3];
    s32 channel_no;
    s32 index;
    slot=params->slot;
    row=*owner;
    state=params->state;
    bank=&D_005BC440[row];
    channel_no=(s32)((u32)slot+1);
    index=params->index;
    channel=&(*bank)[channel_no];
    channel->index=index;
  }
  if (!(channel->rate < 0.0f))
  {
    channel->time = 0.0f;
  }
  else
  {
    ChannelResource *resource=channel->data;
    s32 frame_index=channel->index;
    FrameRecord *frames=resource->frames;
    channel->time=(f32)(s32)((u32)frames[frame_index].count-1);
  }
  channel->state = state;
  dispatch_transform_channel_sample(channel->dest, (u8 *)channel->data, channel->index, channel->time);
  frames_after = channel->data->frames;
  counter = (s32 *) ((*((u8 **) (arg1 + 0x38))) + 0x68);
  count = frames_after[channel->index].count;
  if (counter[1] == 0)
  {
    sum = (s32)((u32)count + (u32)((s32) D_004708F0[*(*((s32 **) arg0))]));
    counter[0] = sum;
  }
  else
  {
    counter[0] = (s32)((u32)counter[0]+(u32)count);
  }
  counter[1] = 1;
  *((s32 (**)(u8 *,u8 *)) (arg0 + 0x10)) = FUN_002ac9f0;
  return 3;
}





