#include "kite_tension.h"
#include <assert.h>
#include <math.h>
int main(void){kt_state s; float n;
 kt_init(&s,100); assert(!kt_sample(&s,10,&n));
 assert(!kt_calibrate(&s,1000,1000,10)); assert(kt_calibrate(&s,1000,2000,10));
 assert(kt_sample(&s,1500,&n)&&fabsf(n-5)<0.001f); assert(s.peak_n==5);
 assert(kt_sample(&s,900,&n)&&n==0); assert(s.peak_n==5);
 assert(!kt_sample(&s,NAN,&n)); assert(!kt_calibrate(&s,0,1,0)); return 0; }
