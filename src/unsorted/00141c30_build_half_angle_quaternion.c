void build_half_angle_quaternion(float result[4], const float left[4], const float right[4])
{
  /* VU0 macro code */
  asm volatile {
    lqc2 vf1, 0(left)
    lqc2 vf2, 0(right)
    vadd.xyz vf2, vf2, vf1
    vmul.xyzw vf3, vf2, vf2
    vaddy.x vf3, vf3, vf3y
    vaddz.x vf3, vf3, vf3z
    vrsqrt Q, vf0w, vf3x
    vwaitq
    vmulq.xyz vf2, vf2, Q
    vopmula.xyz ACC, vf1, vf2
    vopmsub.xyz vf3, vf2, vf1
    vmul.xyz vf2, vf1, vf2
    vaddy.x vf2, vf2, vf2y
    vaddz.x vf2, vf2, vf2z
    vmulx.w vf3, vf0, vf2x
  }
  /* VU0 macro code */
  asm {
    sqc2 vf3, 0(result)
  }
}
