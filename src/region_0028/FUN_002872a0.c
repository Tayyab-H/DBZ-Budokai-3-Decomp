#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;
typedef void (*StageMenuTick)(tcb_record *);

/* Warning: missing "jr $ra" in last block of FUN_002872a0 (.L00287878). */

s32 FUN_00143d60(s32, s32, s32, s32 *);
s32 FUN_00143f20(s32, s32, f32);
M2C_UNK FUN_00284aa0();
M2C_UNK FUN_00285ef0();
void FUN_002861b0(void *);
void FUN_00286650(u8 *);
void FUN_00286840(u8 *);
void FUN_00286da0(void *, u32);
void FUN_002b5fd0(u64, u8);
struct RenderRecordNode *acquire_render_record_node(void *, f32);
u32 advance_pseudorandom_state(s32);
struct CollectRenderNode;
void collect_render_node_graph(struct CollectRenderNode *, s32);
void set_resource_translation_context(u8 *, s32);
extern s16 D_00453490[][2];
extern u8 D_0046B860[];
extern u8 D_0046B861[];
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u16 D_00492FCE[];
extern u16 D_00492FD2[];
extern u16 D_00493032[];
extern u16 D_00493086[];
extern u16 D_0049308A[];
extern u16 D_004930EA[];
extern s8 D_004B4B56[];
extern s8 D_004B4B5B[];
extern f32 D_004E0614[];
extern void FUN_00287060(tcb_record *);
extern void FUN_002870d0(tcb_record *);
extern void FUN_00287110(tcb_record *);

static inline u8 *scene_at_byte_offset(u8 *scene, u32 offset)
{
    /* Scene records use byte offsets in the EE 32-bit address space. */
    return (u8 *)(offset + (u32)scene);
}

void FUN_002872a0(tcb_record *record)
{
    u8 *arg0 = (u8 *)record;
  StageMenuTick var_v0_2;
  StageMenuTick var_v0_3;
  StageMenuTick var_v0_4;
  s8 *new_var8;
  s16 temp_v1;
  s16 selection_code;
  s32 temp_a0_2;
  s8 *new_var;
  s32 temp_a0_3;
  s32 temp_a0_4;
  unsigned short temp_s0;
  unsigned int new_var7;
  u16 temp_s0_2;
  u16 var_s2;
  unsigned long new_var5;
  s16 var_v0;
  u16 var_s1;
  u16 temp_a1;
  s32 temp_a1_2;
  u8 temp_a0;
  u8 temp_v0;
  StageMenuTick new_var3;
  u8 *new_var2;
  u8 var_s0;
  u8 temp_v1_2;
  s8 *new_var4;
  u8 new_var6;
  s32 var_a2;
  u8 *temp_s3;
  u8 *var_a1;

  var_s2 = 0;
  var_s1 = 0;
  temp_s3 = *((u8 **) (((s8 *) arg0) + 0x30));
  temp_a1 = *((u16 *) (((s8 *) temp_s3) + 0x240));
  var_s0 = 0;
  if ((*((u16 *) (((s8 *) temp_s3) + 0x23E))) != temp_a1)
  {
    FUN_00286da0(temp_s3, temp_a1);
  }
  new_var = (s8 *) temp_s3;
  temp_a1_2 = *((u16 *) (new_var + 0x23C));
  if (temp_a1_2 & 2)
  {
    var_s0 |= 1;
    var_s1 |= *D_00492FCE;
    var_s1 = var_s1 & 0xFFFF;
    var_s2 |= (u16)(*D_00492FD2 | *D_00493032);
  }
  if (temp_a1_2 & 4)
  {
    var_s0 |= 2;
    var_s1 |= *D_00493086;
    var_s2 |= (u16)(*D_0049308A | *D_004930EA);
  }
  if ((var_s1 & 0xFFFF) & 1)
  {

    FUN_002b5fd0(0x0082004001000000ULL, (u8)var_s0);
    var_s2 = 0;
    var_s1 = 0;
  }
  temp_s0 = var_s1 & 0xFFFF;
  if (temp_s0 & 0x6000)
  {
    FUN_00143f20(0, 0, *D_004E0614);
    if (!((*D_004E0614) <= 0.0f))
    {
      FUN_00143d60(0, 0, 3, 0);
    }
    FUN_00286840(temp_s3);
    ;
    temp_s3[0x262] = 4;
    temp_s3[0x264] = 4;
    *D_004B4B56 = (s8) (*((s16 *) (new_var + 0x25C)));
    if ((*((s16 *) (new_var + 0x25C))) == 0xC)
    {
      *(s16 *)(temp_s3 + 0x25C) = *(s16 *)(scene_at_byte_offset(temp_s3, (advance_pseudorandom_state(8) % (u32)(temp_s3[0x261] - 1)) * 2) + 0x242);
      var_v0 = (s16)((advance_pseudorandom_state(8) >> 2) & 1);

    }
    else
    {
      if (temp_s0 & 0x4000)
        var_v0 = 0;
      else
        var_v0 = 1;
    }
    var_v0_2 = &FUN_002870d0;
    selection_code = D_00453490[*(s16 *)(new_var + 0x25C)][(s16)var_v0];
    *D_004B4B5B = (s8)selection_code;
    *((s16 *) (((s8 *) (*((u8 **) (new_var + 0x230)))) + 0x34)) = -1;
    *((s8 *) (new_var + 0x263)) = 0;
    *(f32 *)(temp_s3 + 0x28C) = 60.0f;
    if (FUN_002870d0 == 0)
      var_v0_2 = 0;
    else
      var_v0_2 = FUN_002870d0;
    *(s32 *)(arg0 + 0x1C) = (s32)(u32)var_v0_2;
  }
  else
  {
    if (temp_s0 & 0x1000)
    {
      FUN_00143f20(0, 0, *D_004E0614);
      if (!((*D_004E0614) <= 0.0f))
      {
        FUN_00143d60(0, 0, 5, 0);
      }
      FUN_00286650(temp_s3);
      new_var3 = &FUN_00287060;
      *(f32 *)(temp_s3 + 0x28C) = 60.0f;
      var_v0_3 = new_var3;
      *((s8 *) (((s8 *) temp_s3) + 0x264)) = 5;
      if (FUN_00287060 == 0)
        var_v0_3 = 0;
      else
        var_v0_3 = FUN_00287060;
      *(s32 *)(arg0 + 0x1C) = (s32)(u32)var_v0_3;
    }
    else
    {
      if ((temp_s0 & 0x8000) && ((*((s16 *) (new_var + 0x25C))) != 0xC))
      {
        FUN_00143f20(1, 0, *D_004E0614);
        if (!((*D_004E0614) <= 0.0f))
        {
          FUN_00143d60(1, 0, 0xE, 0);
        }
        temp_a0 = *((u8 *) (new_var + 0x261));
        new_var4 = ((s8 *) temp_s3) + 0x26C;
        var_a2 = 0;
        if ((s32)var_a2 < (s32)temp_a0)
        {
          var_a1 = temp_s3;
          loop_33:
          if ((*((s16 *) (((s8 *) var_a1) + 0x4C))) == 0xC)
          {
            *((s8 *) (((s8 *) temp_s3) + 0x263)) = 0;
            temp_s3[0x260] = (u8)var_a2;
            *((s16 *) (((s8 *) temp_s3) + 0x25C)) = 0xC;
            *(s32 *)(temp_s3 + 0x270) = *(s32 *)(scene_at_byte_offset(temp_s3, var_a2 * 0xC) + 0x48);
            new_var2 = temp_s3;
            *(s32 *)(temp_s3 + 0x26C) = *(s32 *)(new_var + 0x270);
            *((s32 *) (((s8 *) temp_s3) + 0x274)) = 0;
            *(f32 *)(temp_s3 + 0x27C) = 0.0f;
            *((s8 *) (new_var + 0x262)) = 2;
            *((s8 *) (new_var + 0x264)) = 2;
            *((s16 *) (((s8 *) (*((u8 **) (new_var + 0x230)))) + 0x34)) = (s16) (*((s16 *) (new_var + 0x25C)));
            *((s8 *) (new_var + 0x263)) = 0;
            temp_v1 = *((s16 *) (((s8 *) temp_s3) + 0x25C));
            if ((*((s16 *) (new_var2 + 0x25E))) != temp_v1)
            {
              *((s16 *) (new_var + 0x25E)) = temp_v1;
              temp_a0_2 = *((s32 *) (new_var + 4));
              D_00470704 = temp_a0_2;
              D_0047070C = 0x7000;
              D_00470708 = 0;
              set_resource_translation_context((u8 *)temp_a0_2, 0x7000);

              D_00470238 = 0;
              temp_a0_3 = *((s32 *) (temp_s3 + 0x18));
              if (temp_a0_3 != 0)
              {
                collect_render_node_graph((struct CollectRenderNode *)temp_a0_3, 1);

              }
              *(struct RenderRecordNode **)(temp_s3 + 0x18) = acquire_render_record_node(
                (*(void ***)(*(u8 **)temp_s3 + 0x1C))[D_0046B860[2 * *(s16 *)(temp_s3 + 0x25C)]], 0.0f);
              temp_a0_4 = *((s32 *) (new_var + 0x28));
              if (temp_a0_4 != 0)
              {
                collect_render_node_graph((struct CollectRenderNode *)temp_a0_4, 1);
              }
              *(struct RenderRecordNode **)(temp_s3 + 0x28) = acquire_render_record_node(
                (*(void ***)(*(u8 **)temp_s3 + 0x1C))[D_0046B861[2 * *(s16 *)(temp_s3 + 0x25C)]], 0.0f);
            }
          }
          else
          {
            var_a2 += 1;
            var_a1 += 0xC;
            if (((s32) var_a2) >= ((s32) temp_a0))
            {
            }
            else
            {
              goto loop_33;
            }
          }

        }
      }
      else
      {
        temp_s0_2 = var_s2 & 0xFFFF;
        if (temp_s0_2 & 0xA0)
        {

          FUN_00143f20(1, 0, *D_004E0614);
          if (!((*D_004E0614) <= 0.0f))
          {
            FUN_00143d60(1, 0, 0xE, 0);
          }
          if (temp_s0_2 & 0x20)
          {
            temp_v1_2 = *((u8 *) (temp_s3 + 0x260));
            if (((s32) temp_v1_2) < ((*((u8 *) (new_var + 0x261))) - 1))
            {
              *((u8 *) (((s8 *) temp_s3) + 0x260)) = (u8) (temp_v1_2 + 1);
            }
            else
            {
              *((u8 *) (((s8 *) temp_s3) + 0x260)) = 0U;
            }
            *((s32 *) (((s8 *) temp_s3) + 0x274)) = (s32) (*((s32 *) (((s8 *) temp_s3) + 0x278)));
          }
          else
          {
            if (temp_s0_2 & 0x80)
            {
              temp_v0 = *((u8 *) (temp_s3 + 0x260));
              if (((s32) temp_v0) > 0)
              {
                *((u8 *) (((s8 *) temp_s3) + 0x260)) = (u8) (temp_v0 - 1);
              }
              else
              {
                *((s8 *) (new_var + 0x260)) = (s32) ((*((u8 *) (new_var + 0x261))) - 1);
              }
              *(u32 *)(temp_s3 + 0x274) = 0u - *(u32 *)(new_var + 0x278);
            }
          }
          *((s8 *) (new_var + 0x263)) = 0;
          var_v0_4 = &FUN_00287110;
          *(s16 *)(temp_s3 + 0x25C) = *(s16 *)(scene_at_byte_offset(temp_s3, temp_s3[0x260] * 0xC) + 0x4C);
          *(s32 *)(temp_s3 + 0x270) = *(s32 *)(scene_at_byte_offset(temp_s3, temp_s3[0x260] * 0xC) + 0x48);
          *(f32 *)(temp_s3 + 0x27C) = 12.0f;
          *((s8 *) (new_var + 0x262)) = 3;
          *((s8 *) (new_var + 0x264)) = 3;
          if (FUN_00287110 == 0)
            var_v0_4 = 0;
          else
            var_v0_4 = FUN_00287110;
          *(s32 *)(arg0 + 0x1C) = (s32)(u32)var_v0_4;
          *(s16 *)(*(u8 **)(new_var + 0x230) + 0x34) = -1;
          temp_s3[0x263] = 0;
        }
      }
    }
  }
  FUN_00284aa0(temp_s3);
  FUN_002861b0(temp_s3);
  FUN_00285ef0(temp_s3);
}













