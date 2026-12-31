#include "motion_object.h"
extern float MEM_CopySq_0011f680(float,float);
static inline float sqrt_v(float x) { float r; /* EE FPU sqrt primitive */ asm volatile { sqrt.s r, x } return r; }
void motion_quaternion_to_angle_triplet(int *first_angle,int *second_angle,int *third_angle,const MotionQuaternion *rotation) {
    MotionQuaternion q;
    float xx;
    float xy;
    float xz;
    float xw;
    float yz;
    float yw;
    float zz;
    float zw;
    float ns;
    float cos0;
    float sin0;
    float sin1;
    float cos1;
    float mag;
    float a;
    float nc;
    float b;
    float c;
    float d;
    float yy;
    normalize_motion_quaternion(&q,rotation);
    xx=q.x*q.x;
    xy=q.x*q.y;
    xz=q.x*q.z;
    xw=q.x*q.w;
    yy=q.y*q.y;
    yz=q.y*q.z;
    yw=q.y*q.w;
    zz=q.z*q.z;
    zw=q.z*q.w;
    cos0=1.0f-2.0f*(yy+zz);
    sin0=2.0f*(xy+zw);
    sin1=2.0f*(xz-yw);
    {float pitch_squared = 1.f - (sin1 * sin1);
    if (!(pitch_squared <= 0.f)) cos1=sqrt_v(pitch_squared); else cos1=0.0f;}
    *second_angle=(int)(32768.0f*MEM_CopySq_0011f680(-sin1,cos1)/3.141592f);
    mag=cos0*cos0;
    mag=sqrt_v(mag+sin0*sin0);
    if(mag==0.0f) {ns=0.0f;nc=1.0f;}
    else {ns=sin0/mag;nc=cos0/mag;}
    a=2.0f*(xy-zw);
    b=2.0f*(xz+yw);
    c=1.0f-2.0f*(xx+zz);
    d=2.0f*(yz-xw);
    *first_angle=(int)(32768.0f*MEM_CopySq_0011f680(b*ns-d*nc,c*nc-a*ns)/3.141592f);
    *third_angle=(int)(32768.0f*MEM_CopySq_0011f680(ns,nc)/3.141592f);
}



