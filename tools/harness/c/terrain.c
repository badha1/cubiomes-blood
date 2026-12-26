#include "terrainnoise.h"
#include "finders.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
static uint64_t bits(double d){uint64_t u;memcpy(&u,&d,8);if(d!=d)return 1;return u;}
static uint64_t fd(const double*a,int n){uint64_t h=1469598103934665603ULL;for(int i=0;i<n;i++){h^=bits(a[i]);h*=1099511628211ULL;}return h;}
static uint64_t f8(const uint8_t*a,size_t n){uint64_t h=1469598103934665603ULL;for(size_t i=0;i<n;i++){h^=a[i];h*=1099511628211ULL;}return h;}
static uint64_t fi32(const int*a,size_t n){uint64_t h=1469598103934665603ULL;for(size_t i=0;i<n;i++){h^=(uint32_t)a[i];h*=1099511628211ULL;}return h;}
static double T(){struct timespec a;clock_gettime(CLOCK_MONOTONIC,&a);return a.tv_sec*1e9+a.tv_nsec;}
static int P[][2]={{0,0},{-38,-64},{23175,2},{-187504,181252}};
int main(int c,char**v){
 if(c>1){int M[]={MC_1_12,MC_1_16,MC_1_18,MC_NEWEST};for(int k=0;k<6;k++){int mc=k<4?M[k]:MC_1_21,d=k<4?0:k==4?-1:1;TerrainNoise*t=calloc(1,sizeof*t);setupTerrainNoise(t,mc,0);initTerrainNoise(t,5,d);int ch=k==2||k==3?48:k==5?32:k==4?16:32;static int ys[128*128];double a=T();generateRegion(t,70,0,8,8,NULL,0,ch,ys,1);printf("%d %d %.0f us/chunk %llu\n",mc,d,(T()-a)/64e3,(unsigned long long)fi32(ys,128*128));}return 0;}
 for(int m=MC_B1_8;m<=MC_NEWEST;m++)for(int d=-1;d<=1;d++){ if(d==1&&m<MC_1_9)continue;if(d==-1&&m<MC_1_16_1)continue;
  for(int s=0;s<2;s++){TerrainNoise*t=calloc(1,sizeof*t);setupTerrainNoise(t,m,s&&m>MC_B1_7?LARGE_BIOMES:0);uint64_t seed=(uint64_t)s*0x9E3779B97F4A7C15ULL;initTerrainNoise(t,seed,d);
   int top=(m>=MC_1_18&&d==0)?48:32,ch=d==1?4:8;
   for(int p=0;p<4;p++){int cw=d==1?2:4;double col[49];
     for(int i=0;i<4;i++){sampleNoiseColumn(t,P[p][0]*cw+i*3,P[p][1]*cw-i*7,i,top,col);printf("C %d %d %d %d %d %llu\n",m,d,s,p,i,(unsigned long long)fd(col,top-i+1));}
     for(int f=0;f<2;f++){int w=1+f,h=2-f,lo=f*3,hi=top-f*2,H=(hi-lo)*ch,n=w*h*256;uint8_t*b=calloc(n,H);int*ys=calloc(n,4);
       generateRegion(t,P[p][0],P[p][1],w,h,(void*)b,lo,hi,ys,f);printf("R %d %d %d %d %d %llu %llu\n",m,d,s,p,f,(unsigned long long)f8(b,(size_t)n*H),(unsigned long long)fi32(ys,n));free(b);free(ys);}
     if(m>=MC_1_18&&d==0)for(int i=0;i<60;i++){int x=P[p][0]*16+i*i*3,z=P[p][1]*16-i*29,y=i*7-70;
       double r=sampleSpaghettiRoughness(t,x,y,z),e=sampleEntrances(t,x,y,z,r);
       double a[]={r,e,sampleSpaghetti2dThicknessModulator(t,x,y,z),sampleSpaghetti2d(t,x,y,z),sampleSpaghetti3d(t,x,y,z),sampleCaveEntrance(t,x,y,z),sampleCaveLayer(t,x,y,z),sampleSlopedCheese(t,x,y,z,.1,4.,.2),sampleCaveCheese(t,x,y,z,1.7),samplePillars(t,x,y,z),sampleNoodle(t,x,y,z),sampleUnderground(t,x,y,z,r,e,2.),sampleFinalDensity(t,x,y,z,r,e,i*.1-1)};
       printf("N %d %d %d %d %d",m,s,p,i,samplePreliminarySurfaceLevel(t,x,z));for(int k=0;k<13;k++)printf(" %llu",(unsigned long long)bits(a[k]));puts("");}
   }free(t);}}
}
