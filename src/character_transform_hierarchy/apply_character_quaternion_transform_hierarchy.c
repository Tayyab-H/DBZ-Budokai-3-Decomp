#include "character_transform_hierarchy.h"
#include "motion_object.h"
#include "vu_matrix_state.h"



void apply_character_quaternion_transform_hierarchy(CharacterTransformNode *node)
{
  CharacterTransformNode *level_1 = node->child;
  if (level_1 != 0) {
    CharacterTransformNode *level_2 = level_1->child;
    if (level_2 != 0) {
      CharacterTransformNode *level_3 = level_2->child;
      if (level_3 != 0) {
        CharacterTransformNode *level_4 = level_3->child;
        if (level_4 != 0) {
          CharacterTransformNode *level_5 = level_4->child;
          if (level_5 != 0) {
            CharacterTransformNode *level_6 = level_5->child;
            if (level_6 != 0) {
              CharacterTransformNode *level_7 = level_6->child;
              if (level_7 != 0) {
                CharacterTransformNode *level_8 = level_7->child;
                if (level_8 != 0) {
                  if (level_8->child != 0) {
                    apply_character_quaternion_transform_hierarchy(level_8->child);
                  }
                  apply_quaternion_transform_to_vu_matrix((const struct MotionQuaternion *)level_8, (const struct MotionVector4 *)((char *)level_8 + 0x10));
                }
                apply_quaternion_transform_to_vu_matrix((const struct MotionQuaternion *)level_7, (const struct MotionVector4 *)((char *)level_7 + 0x10));
              }
              apply_quaternion_transform_to_vu_matrix((const struct MotionQuaternion *)level_6, (const struct MotionVector4 *)((char *)level_6 + 0x10));
            }
            apply_quaternion_transform_to_vu_matrix((const struct MotionQuaternion *)level_5, (const struct MotionVector4 *)((char *)level_5 + 0x10));
          }
          apply_quaternion_transform_to_vu_matrix((const struct MotionQuaternion *)level_4, (const struct MotionVector4 *)((char *)level_4 + 0x10));
        }
        apply_quaternion_transform_to_vu_matrix((const struct MotionQuaternion *)level_3, (const struct MotionVector4 *)((char *)level_3 + 0x10));
      }
      apply_quaternion_transform_to_vu_matrix((const struct MotionQuaternion *)level_2, (const struct MotionVector4 *)((char *)level_2 + 0x10));
    }
    apply_quaternion_transform_to_vu_matrix((const struct MotionQuaternion *)level_1, (const struct MotionVector4 *)((char *)level_1 + 0x10));
  }
  apply_quaternion_transform_to_vu_matrix((const struct MotionQuaternion *)node, (const struct MotionVector4 *)((char *)node + 0x10));
}
