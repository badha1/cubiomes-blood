#include "noise.h"
#include <stdio.h>
#include <string.h>
#include <time.h>
static void p(double d){uint64_t u;memcpy(&u,&d,8);printf("%llu\n",(unsigned long long)u);}
int main(int c,char**v){
  if(c>1){PerlinNoise o[16];OctaveNoise n;uint64_t s;setSeed(&s,1);octaveInit(&n,&s,o,-15,16);
    struct timespec a,b;clock_gettime(CLOCK_MONOTONIC,&a);double t=0;for(int i=0;i<1000000;i++)t+=sampleOctave(&n,i*0.37,3.3,i*0.11);
    clock_gettime(CLOCK_MONOTONIC,&b);p(t);fprintf(stderr,"c octave %f ns/sample\n",((b.tv_sec-a.tv_sec)*1e9+(b.tv_nsec-a.tv_nsec))/1e6/16);
    clock_gettime(CLOCK_MONOTONIC,&a);for(int i=0;i<200000;i++)octaveInit(&n,&s,o,-3,4);clock_gettime(CLOCK_MONOTONIC,&b);p(o[0].a);
    fprintf(stderr,"c init %f ns/octave\n",((b.tv_sec-a.tv_sec)*1e9+(b.tv_nsec-a.tv_nsec))/8e5);return 0;}
  for(int k=0;k<50;k++){
    uint64_t s;setSeed(&s,k*7919ULL);PerlinNoise o[32];OctaveNoise n;
    octaveInit(&n,&s,o,-7-k%4,8);
    for(int i=0;i<20;i++){double x=i*13.7-100*k,y=i%3?i*0.9-5:0,z=k*3.1-i;
      p(sampleOctave(&n,x,y,z));p(sampleOctaveAmp(&n,x,y,z,0.7,0.3*i,i&1));p(samplePerlin117(o,x,y,z,0.5,1.1));p(sampleOctaveBeta17Biome(&n,x,z));}
    Xoroshiro xr;xSetSeed(&xr,k*104729ULL);DoublePerlinNoise d;double amp[]={k%2?1.5:0,0,1,0,1,k%3?0:2,0};
    printf("%d\n",xDoublePerlinInit(&d,&xr,o,amp,-10,7,k%5?-1:3));p(d.amplitude);
    for(int i=0;i<20;i++)p(sampleDoublePerlin(&d,i*31.7-k,i,i*-17.3));
    xOctaveLegacyInit(&n,&xr,o,-5,4);p(sampleOctave(&n,k,k*2,1.5));
    for(int i=0;i<10;i++){printf("%d\n",xNextIntJ(&xr,5+i));printf("%d\n",xNextInt(&xr,7+i));p(xNextDoubleJ(&xr));p(xNextFloat(&xr));p(nextDouble(&s));p(nextFloat(&s));printf("%d\n",nextIntBetween(&s,-3,i+9));p(mthSin(i*1.3-k));p(mthCos(i*1.3-k));}
  }}
