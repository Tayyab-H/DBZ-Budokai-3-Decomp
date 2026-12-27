#include "m2c_prelude.h"
void FUN_001c3af0(u8 *);
void FUN_001d8cd0(u8 *);
void FUN_001dcb70(u8 *);
void FUN_001dcc90(u8 *);
void apply_character_animation_constraint_transform(u8 *, s32);
void apply_character_motion_contact_displacement(u8 *);
void apply_masked_motion_matrix_offsets(u8 *, s32);
void build_character_animation_matrix(u8 *, s32);
void copy_motion_primary_to_alternate(void *);
void install_character_transform_resource_context(void *);
void pull_character_pair_toward_spacing_threshold(void);
void resolve_character_pair_collision_spacing(u8 *, u8 *);
void update_character_animation_heading(u8 *, s32, f32);
void update_character_animation_linked_state(u8 *);
void update_character_animation_pair_state(u8 *);
void update_character_motion_constraint_heights(u8 *);
void update_character_post_execution_state(u8 *);
extern void (*D_00468600[])(u8 *);
extern void (*D_004686B4[])(u8 *);
extern u8 *D_00470570;
#define COUNT(p) (*(s32 *)((p) + 0x88D8))
#define CHAR(p) (*(u8 **)((p) + 0x88DC))
void run_character_post_execution_task(void)
{
  struct 
  {
    s32 outer;
    s32 inner;
  } pair;
  u8 *scan_value;
  u8 *q;
  struct 
  {
    u8 *character;
    u8 *outer;
  } pair_scan;
  u8 *base;
  s32 i;
  u8 *walk;
  u8 *characters;
  base = D_00470570;
  characters = base + 0x830;
  if ((*((s32 *) (base + 0x88EC))) == 0)
  {
    i = 0;
    if (0 < (*((s32 *) (base + 0x88D8))))
    {
      walk = base;
      do
      {
        scan_value = *((u8 **) (walk + 0x88DC));
        D_00468600[*((s16 *) (scan_value + 0xCAC))](scan_value);
        if ((*((s8 *) (scan_value + 0x133C))) == 0)
        {
          D_004686B4[0](scan_value);
        }
        i++;
        walk += 4;
      }
      while (i < (*((s32 *) (base + 0x88D8))));
    }
    update_character_animation_pair_state(*((u8 **) (D_00470570 + 0x88DC)));
    update_character_animation_pair_state(*((u8 **) (D_00470570 + 0x88E0)));
    pull_character_pair_toward_spacing_threshold();
    update_character_animation_linked_state(*((u8 **) (D_00470570 + 0x88DC)));
    update_character_animation_linked_state(*((u8 **) (D_00470570 + 0x88E0)));
    if ((*((s8 *) (base + 0x8AAE))) != 0)
    {
      pair.outer = 0;
      pair.inner = 0;
      if (0 < (*((s32 *) (base + 0x88D8))))
      {
        pair_scan.outer = base;
        do
        {
          q = *((u8 **) (pair_scan.outer + 0x88DC));
          pair.inner = 0;
          if (0 < (*((s32 *) (base + 0x88D8))))
          {
            walk = base + 0x88DC;
            scan_value = base + 0x88D8;
            do
            {
              pair_scan.character = *((u8 **) walk);
              if (pair.inner != pair.outer)
              {
                resolve_character_pair_collision_spacing(q, pair_scan.character);
              }
              pair.inner++;
              walk += 4;
            }
            while (pair.inner < (*((s32 *) scan_value)));
          }
          pair.outer++;
          pair_scan.outer += 4;
        }
        while (pair.outer < (*((s32 *) (base + 0x88D8))));
      }
      apply_character_motion_contact_displacement(*((u8 **) (D_00470570 + 0x88DC)));
      apply_character_motion_contact_displacement(*((u8 **) (D_00470570 + 0x88E0)));
    }
    i = 0;
    if (0 < (*((s32 *) (base + 0x88D8))))
    {
      walk = base;
      do
      {
        scan_value = *((u8 **) (walk + 0x88DC));
        update_character_animation_heading(scan_value, 0, *((f32 *) (scan_value + 0x17BC)));
        build_character_animation_matrix(scan_value, 0);
        FUN_001dcc90(scan_value);
        FUN_001dcb70(scan_value);
        install_character_transform_resource_context(*((void **) (scan_value + 0xB88)));
        copy_motion_primary_to_alternate(*((void **) (scan_value + 0xB88)));
        if ((*((s8 *) (scan_value + 0x1FFE))) == 0)
        {
          update_character_motion_constraint_heights(scan_value);
        }
        i++;
        walk += 4;
      }
      while (i < (*((s32 *) (base + 0x88D8))));
    }
    i = 0;
    if (0 < (*((s32 *) (base + 0x88D8))))
    {
      walk = characters;
      do
      {
        apply_character_animation_constraint_transform(walk, -1);
        if ((*((s8 *) (walk + 0x133C))) == 0)
        {
          apply_masked_motion_matrix_offsets(walk + 0xCD0, -1);
        }
        update_character_post_execution_state(walk);
        FUN_001d8cd0(walk);
        i++;
        walk += 0x2020;
      }
      while (i < (*((s32 *) (base + 0x88D8))));
    }
    i = 0;
    if (0 < (*((s32 *) (base + 0x88D8))))
    {
      do
      {
        FUN_001c3af0(characters);
        i++;
        characters += 0x2020;
      }
      while (i < (*((s32 *) (base + 0x88D8))));
    }
    *((s8 *) (base + 0x8976)) = ((*((s8 *) (base + 0x8976))) + 1) % (*((s32 *) (D_00470570 + 0x88D8)));
  }
}




