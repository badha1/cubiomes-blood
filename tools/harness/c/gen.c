#include "generator.h"
#include "finders.h"
#include "util.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
static uint64_t fnv(const int*a,size_t n){uint64_t h=1469598103934665603ULL;for(size_t i=0;i<n;i++){h^=(uint32_t)a[i];h*=1099511628211ULL;}return h;}
static uint64_t bits(double d){uint64_t u;memcpy(&u,&d,8);if(d!=d)return 1;return u;}
static int B[][2]={{0,0},{-608,-1024},{370800,32},{-3000064,2900032},{1056,-2016}};
static int S[][3]={{17,9,1},{1,1,1},{8,12,5}};
static int fl(int a,int b){return a>=0?a/b:-((-a+b-1)/b);}
static double T(){struct timespec a;clock_gettime(CLOCK_MONOTONIC,&a);return a.tv_sec*1e9+a.tv_nsec;}
int main(int c,char**v){
 if(c>1){
  struct{int mc,dim,sc,n;}K[]={{MC_1_18,0,4,256},{MC_NEWEST,0,4,256},{MC_1_21,0,16,256},{MC_1_21,0,1,256},{MC_1_16,-1,4,256},{MC_1_21,1,16,256},{MC_1_21,1,4,256},{MC_B1_7,0,4,64},{MC_B1_7,0,1,128}};
  for(int k=0;k<9;k++){Generator g;setupGenerator(&g,K[k].mc,0);Range r={K[k].sc,0,0,K[k].n,K[k].n,15,1};applySeed(&g,K[k].dim,0);int*b=allocCache(&g,r);uint64_t h=0;double t=T();
   for(int s=0;s<8;s++){applySeed(&g,K[k].dim,s);r.x=s*300+100;genBiomes(&g,b,r);h+=fnv(b,r.sx*r.sz);}
   printf("c %d dim%d 1:%d %.1f ns/cell %llu\n",K[k].mc,K[k].dim,K[k].sc,(T()-t)/8/r.sx/r.sz,(unsigned long long)h);}
  return 0;}
 int e[]={1,4,16,64,256};
 for(int m=MC_B1_7;m<=MC_NEWEST;m++)for(int f=0;f<8;f++){
  if((f&2)&&m>MC_B1_7)continue; if((f&4)&&(m<MC_1_13||m>MC_1_17))continue;
  Generator g;setupGenerator(&g,m,f);
  for(int d=-1;d<=1;d++){ if(d&&f)continue; if(d==1&&m<MC_1_0)continue;
   for(int s=0;s<3;s++){uint64_t seed=(uint64_t)s*s*0x9E3779B97F4A7C15ULL;applySeed(&g,d,seed);
    for(int k=0;k<5;k++)for(int a=0;a<5;a++)for(int q=0;q<3;q++){
     Range r={e[k],fl(B[a][0],e[k]),fl(B[a][1],e[k]),S[q][0],S[q][1],a*7-9,S[q][2]};
     if(m<=MC_B1_7&&q==0&&k==0)r.sx=20;
     int*b=allocCache(&g,r);genBiomes(&g,b,r);
     printf("G %d %d %d %d %d %d %d %llu\n",m,f,d,s,k,a,q,(unsigned long long)fnv(b,(size_t)r.sx*r.sy*r.sz));free(b);}
    if(f<2)for(int a=0;a<5;a++){float y[63];int id[63];memset(y,0,252);memset(id,0,252);SurfaceNoise sn;initSurfaceNoise(&sn,d,seed,m);
     if(d==-1)continue; int er=mapApproxHeight(y,d==0&&m>MC_B1_7?id:0,&g,&sn,fl(B[a][0],4),fl(B[a][1],4),9,7);
     printf("H %d %d %d %d %d %d %llu %llu\n",m,f,d,s,a,er==0,(unsigned long long)fnv((int*)y,63),(unsigned long long)fnv(id,63));}
   }}}
 for(int m=MC_1_9;m<=MC_NEWEST;m+=2)for(int s=0;s<3;s++){
  EndNoise en;setEndSeed(&en,m,s*77);SurfaceNoise sn;initSurfaceNoise(&sn,DIM_END,s*77,m);
  for(int i=0;i<40;i++)printf("%d\n",getEndSurfaceHeight(m,s*77,i*57-900,i*i*31-1500));
  for(int i=0;i<4;i++)for(int k=0;k<5;k++){float y[24*17];mapEndSurfaceHeight(y,&en,&sn,fl(B[k][0],1<<i),fl(B[k][1],1<<i)-5,24,17,1<<i,k*20);printf("%llu\n",(unsigned long long)fnv((int*)y,24*17));}
 }
 for(int s=0;s<20;s++)for(int m=MC_1_16;m<=MC_1_21;m+=6)for(int d=-1;d<=1;d++){
  BlendedNoise bn;initBlendedNoise(&bn,s*12345,d,m);SurfaceNoise sn;initSurfaceNoise(&sn,d?1:0,s*12345,m);
  for(int i=0;i<30;i++){int x=i*i*37-500*s,y=i*9-64,z=-i*201+s;
   printf("%llu\n",(unsigned long long)bits(sampleBase3dNoise(&bn,x,y,z)));
   printf("%llu\n",(unsigned long long)bits(sampleSurfaceNoise(&sn,x,y,z)));
   printf("%llu\n",(unsigned long long)bits(sampleSurfaceNoiseBetween(&sn,x,y,z,-20,20)));}}
 for(int m=MC_1_18;m<=MC_NEWEST;m++)for(int l=0;l<2;l++){
  BiomeNoise bn;initBiomeNoise(&bn,m);setBiomeSeed(&bn,m*999983ULL,l);uint64_t dat=0;
  for(int i=0;i<400;i++){int x=i*i*7-20000,y=i%96-16,z=9000-i*i*11;int64_t np[6]={0};
   int id=sampleBiomeNoise(&bn,np,x,y,z,0,i%4);int id2=climateToBiome(m,(uint64_t*)np,&dat);
   float p[4];sampleNoiseParameters(&bn,x,z,p);
   printf("%d %d %lld %lld %lld %lld %lld %lld %llu %llu\n",id,id2,np[0],np[1],np[2],np[3],np[4],np[5],(unsigned long long)dat,(unsigned long long)fnv((int*)p,4));}
  for(int i=0;i<60;i++){int o[4][4][4];uint64_t q=0;genBiomeNoiseChunkSection(&bn,o,i*i-900,i%20-4,-i*31,i%2?&dat:&q);printf("%llu %llu\n",(unsigned long long)fnv((int*)o,64),(unsigned long long)(i%2?dat:q));}
  for(int t=0;t<6;t++)for(int n=-1;n<4;n++){setClimateParaSeed(&bn,m*31,l,t,n);for(int i=0;i<10;i++)printf("%llu\n",(unsigned long long)bits(sampleClimatePara(&bn,0,i*77.7-300,i*-1234.5)));}
 }
 for(int i=-2;i<260;i++){double d=0,s=0;int g=0;int r=getBiomeDepthAndScale(i,&d,&s,&g);printf("%d %llu %llu %d\n",r,(unsigned long long)bits(d),(unsigned long long)bits(s),g);}
}
