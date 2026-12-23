#include "m2c_prelude.h"
#include "ordered_resource_record.h"
#include "angle_lookup.h"

typedef union {
    u128 alignment;
    f32 f[4];
} BurstVector;

typedef struct BurstNode BurstNode;
struct BurstNode {
    BurstNode *next;
    BurstNode *previous;
    f32 age;
    u32 flags;
    BurstVector position;
    BurstVector velocity;
    BurstVector colour;
    f32 uv[4];
    f32 extent;
    f32 size;
    f32 angle;
    f32 frame_time;
    s32 frame_index;
};

typedef struct {
    f32 sine;
    f32 negative_sine;
    f32 cosine;
    f32 wide_cosine;
} BurstBasis;

extern u32 D_0046FD18;
extern const u8 *D_0047064C;
extern const u64 D_0044B7D0[];
extern const BurstVector D_0051D9C0[], D_0051D9D0[];
extern void queue_zbuf_register_update(s32, s32);
extern s32 update_render_state_token_pair(u32, u32);
extern void set_render_dispatch_mode(s32);
extern void flush_render_packet_batch(void);
extern void emit_render_packet_state(s32);
extern void FUN_00134690(s32, u32, s32, u32, u64, s32);
extern void FUN_00135d40(const BurstVector *, const void *, const BurstVector *);
extern void FUN_00135e20(const BurstVector *, const void *, const BurstVector *, const void *);

void FUN_00205550(DescriptorProcessingRecord *record)
{
  struct 
  {
    BurstVector line_tint;
    BurstVector quad_tint;
    BurstVector tex0;
    BurstVector tex1;
    BurstVector tex2;
    BurstVector tex3;
    BurstVector end0;
    BurstVector end1;
    BurstVector end2;
    BurstVector end3;
    BurstBasis line;
    BurstBasis quad;
  } frame;
  const BurstNode *sentinel;
  u64 token;
  const BurstVector *basis_z;
  const void *colour;
  const OrderedResourceDescriptor *desc;
  const BurstNode *node;
  s32 count;
  s32 begin_batch;
  u32 mode;
  u32 previous_token;
  const BurstVector *basis_y;
  u32 texture;
  const BurstVector *quad_position;
  const BurstVector *line_position;
  sentinel = (const BurstNode *) (&record->link_list_head_44);
  token = 0;
  begin_batch = 1;
  basis_z = D_0051D9D0;
  desc = record->descriptor_14;
  count = 0;
  previous_token = D_0046FD18;
  node = (const BurstNode *) ((uintptr_t) record->link_list_anchor_3c);
  basis_y = D_0051D9C0;
  mode = 2;
  if (desc->config_flags_08 & 1u)
  {
    u32 index = *((const u32 *) (((const u8 *) desc) + 0xA0));
    mode |= 0x800u;
    token = D_0044B7D0[index];
  }
  if (desc->config_flags_08 & 2u)
  {
    mode |= 0x1000u;
  }
  queue_zbuf_register_update(0, (desc->config_flags_08 & 0x02000000u) ? (1) : (0));
  if (!(desc->config_flags_08 & 0x01000000u))
  {
    update_render_state_token_pair(0, (D_0046FD18 & 0xFFF9FFFFu) | 0x20000u);
  }
  set_render_dispatch_mode(1);
  if (desc->config_flags_08 & 0x1000u)
  {
    texture = *((const u32 *) (((const u8 *) desc) + 0xA4));
    mode |= 0x24u;
    goto quad_test;
    do
    {
      if (!(node->flags & 1u))
      {
        u32 cos_bits;
        u32 sin_bits;
        u32 negative_bits;
        BurstVector *out;
        u32 wide_bits;
        const u8 *modulation = D_0047064C;
        quad_position = &node->position;
        if (modulation != 0)
        {
          BurstVector *out = &frame.quad_tint;
          const BurstVector *in = &node->colour;
          /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(in)
lqc2 vf2, 0(modulation)
vmul.xyzw vf1, vf1, vf2
sqc2 vf1, 0(out)
}
          colour = &frame.quad_tint;
        }
        else
        {
          colour = &node->colour;
        }
        {
          f32 angle = node->angle;
          f32 extent_left = node->extent;
          f32 extent_right = node->size;
          f32 aspect = desc->aspect_ratio_64;
          f32 unit = 1.0f;
          f32 phase_units = 32768.0f;
          f32 radians = (phase_units * angle) / 180.0f;
          f32 width = unit + aspect;
          f32 extent = extent_left * extent_right;
          s16 phase = (s16) ((s32) radians);
          lookup_phase_sine_cosine((u32) ((s32) phase), &frame.quad.sine, &frame.quad.cosine);
          out = &frame.end0;
          frame.quad.sine *= extent;
          frame.quad.cosine *= extent;
          frame.quad.negative_sine = (-frame.quad.sine) * width;
          frame.quad.wide_cosine = frame.quad.cosine * width;
        }
        {
          f32 cosine = frame.quad.cosine;
          f32 sine = frame.quad.sine;
          f32 negative_sine = frame.quad.negative_sine;
          f32 wide_cosine = frame.quad.wide_cosine;
          /* VU0 macro code */
asm volatile {
lqc2 vf6, 0(basis_z)
lqc2 vf7, 0(basis_z)
lqc2 vf1, 0(basis_y)
mfc1 cos_bits, cosine
mfc1 sin_bits, sine
mfc1 negative_bits, negative_sine
mfc1 wide_bits, wide_cosine
qmtc2 cos_bits, vf2
qmtc2 sin_bits, vf3
qmtc2 negative_bits, vf4
qmtc2 wide_bits, vf5
vmulax.xyz acc, vf6, vf2x
vmaddx.xyz vf6, vf1, vf3x
vmulax.xyz acc, vf7, vf4x
vmaddx.xyz vf7, vf1, vf5x
}
        }
        {
          const BurstVector *position = quad_position;
          /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(position)
vmove.xyzw vf2, vf1
vmove.xyzw vf3, vf1
vmove.xyzw vf4, vf1
vadd.xyz vf8, vf6, vf7
vsub.xyz vf1, vf1, vf6
vadd.xyz vf4, vf4, vf6
vadd.xyz vf2, vf2, vf8
vsub.xyz vf3, vf3, vf8
vadd.xyz vf1, vf1, vf7
vsub.xyz vf4, vf4, vf7
sqc2 vf2, 0x10(out)
sqc2 vf3, 0x20(out)
sqc2 vf1, 0(out)
sqc2 vf4, 0x30(out)
}
        }
        frame.tex0.f[0] = node->uv[0];
        frame.tex0.f[1] = node->uv[1];
        frame.tex0.f[2] = 1.0f;
        frame.tex0.f[3] = 1.0f;
        frame.tex1.f[0] = node->uv[2];
        frame.tex1.f[1] = node->uv[1];
        frame.tex1.f[2] = 1.0f;
        frame.tex1.f[3] = 1.0f;
        frame.tex2.f[0] = node->uv[0];
        frame.tex2.f[1] = node->uv[3];
        frame.tex2.f[2] = 1.0f;
        frame.tex2.f[3] = 1.0f;
        frame.tex3.f[0] = node->uv[2];
        frame.tex3.f[1] = node->uv[3];
        frame.tex3.f[2] = 1.0f;
        frame.tex3.f[3] = 1.0f;
        if (count == 0x80)
        {
          begin_batch = 1;
          count = 0;
          flush_render_packet_batch();
          set_render_dispatch_mode(begin_batch);
        }
        if (begin_batch != 0)
        {
          FUN_00134690(1, mode, 0, texture, token, 0);
          texture = (u32) (-1);
          begin_batch = 0;
        }
        else
        {
          emit_render_packet_state(-1);
        }
        FUN_00135d40(&frame.end0, colour, &frame.tex0);
        FUN_00135d40(&frame.end1, colour, &frame.tex1);
        FUN_00135d40(&frame.end2, colour, &frame.tex2);
        FUN_00135d40(&frame.end3, colour, &frame.tex3);
        count++;
      }
      node = node->next;
      quad_test:
      ;

      ;
    }
    while (node != sentinel);
    goto draw_done;
  }
  {
    goto line_test;
    line_draw:
    if (!(node->flags & 1u))
    {
      u32 cos_bits;
      u32 sin_bits;
      u32 negative_bits;
      BurstVector *out;
      u32 wide_bits;
      line_position = &node->position;
      if (D_0047064C != 0)
      {
        const u8 *modulation = D_0047064C;
        BurstVector *out = &frame.line_tint;
        const BurstVector *in = &node->colour;
        /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(in)
lqc2 vf2, 0(modulation)
vmul.xyzw vf1, vf1, vf2
sqc2 vf1, 0(out)
}
        colour = &frame.line_tint;
      }
      else
      {
        colour = &node->colour;
      }
      {
        f32 angle = node->angle;
        f32 extent_left = node->extent;
        f32 extent_right = node->size;
        f32 aspect = desc->aspect_ratio_64;
        f32 unit = 1.0f;
        f32 phase_units = 32768.0f;
        f32 radians = (phase_units * angle) / 180.0f;
        f32 width = unit + aspect;
        f32 extent = extent_left * extent_right;
        s16 phase = (s16) ((s32) radians);
        lookup_phase_sine_cosine((u32) ((s32) phase), &frame.line.sine, &frame.line.cosine);
        out = &frame.end0;
        frame.line.sine *= extent;
        frame.line.cosine *= extent;
        frame.line.negative_sine = (-frame.line.sine) * width;
        frame.line.wide_cosine = frame.line.cosine * width;
      }
      {
        f32 cosine = frame.line.cosine;
        f32 sine = frame.line.sine;
        f32 negative_sine = frame.line.negative_sine;
        f32 wide_cosine = frame.line.wide_cosine;
        /* VU0 macro code */
asm volatile {
lqc2 vf6, 0(basis_z)
lqc2 vf7, 0(basis_z)
lqc2 vf1, 0(basis_y)
mfc1 cos_bits, cosine
mfc1 sin_bits, sine
mfc1 negative_bits, negative_sine
mfc1 wide_bits, wide_cosine
qmtc2 cos_bits, vf2
qmtc2 sin_bits, vf3
qmtc2 negative_bits, vf4
qmtc2 wide_bits, vf5
vmulax.xyz acc, vf6, vf2x
vmaddx.xyz vf6, vf1, vf3x
vmulax.xyz acc, vf7, vf4x
vmaddx.xyz vf7, vf1, vf5x
}
      }
      {
        const BurstVector *position = line_position;
        /* VU0 macro code */
asm volatile {
lqc2 vf1, 0(position)
vmove.xyzw vf2, vf1
vmove.xyzw vf3, vf1
vmove.xyzw vf4, vf1
vadd.xyz vf8, vf6, vf7
vsub.xyz vf1, vf1, vf6
vadd.xyz vf4, vf4, vf6
vadd.xyz vf2, vf2, vf8
vsub.xyz vf3, vf3, vf8
vadd.xyz vf1, vf1, vf7
vsub.xyz vf4, vf4, vf7
sqc2 vf2, 0x10(out)
sqc2 vf3, 0x20(out)
sqc2 vf1, 0(out)
sqc2 vf4, 0x30(out)
}
      }
      if (count == 0x80)
      {
        begin_batch = 1;
        count = 0;
        flush_render_packet_batch();
        set_render_dispatch_mode(begin_batch);
      }
      if (begin_batch != 0)
      {
        FUN_00134690(1, mode, 0, (u32) (-1), token, 0);
        begin_batch = 0;
      }
      else
      {
        emit_render_packet_state(-1);
      }
      FUN_00135e20(&frame.end0, colour, &frame.end1, colour);
      FUN_00135e20(&frame.end2, colour, &frame.end3, colour);
      count++;
    }

    node = node->next;
    line_test:
    if (node != sentinel)
    {
      goto line_draw;
    }

  }
  draw_done:
  flush_render_packet_batch();

  set_render_dispatch_mode(0);
  update_render_state_token_pair(0, previous_token);
}

