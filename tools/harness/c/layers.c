#include "generator.h"
#include "finders.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
static uint64_t fnv(const int*a,size_t n){uint64_t h=1469598103934665603ULL;for(size_t i=0;i<n;i++){h^=(uint32_t)a[i];h*=1099511628211ULL;}return h;}
static int A[][4]={{0,0,16,16},{-37,-90,13,21},{1000,-5000,1,1},{-3000000,2999999,7,40},{513,77,64,3}};
int main(int c,char**v){
 if(c>1){Generator g;int vs[]={MC_1_7,MC_1_12,MC_1_16};for(int k=0;k<3;k++){setupGenerator(&g,vs[k],0);Range r={4,0,0,256,256,0,0};int*b=allocCache(&g,r);uint64_t h=0;
   struct timespec a,e;clock_gettime(CLOCK_MONOTONIC,&a);
   for(int s=0;s<40;s++){applySeed(&g,0,s);genArea(g.ls.entry_4,b,s*256,0,256,256);h+=fnv(b,65536);}
   clock_gettime(CLOCK_MONOTONIC,&e);printf("c mc%d %.2f ns/cell %llu\n",vs[k],((e.tv_sec-a.tv_sec)*1e9+(e.tv_nsec-a.tv_nsec))/40/65536,(unsigned long long)h);
   setupGenerator(&g,vs[k],0);int*b1=calloc(getMinLayerCacheSize(g.ls.entry_1,512,512),4);clock_gettime(CLOCK_MONOTONIC,&a);h=0;
   for(int s=0;s<20;s++){applySeed(&g,0,s);genArea(g.ls.entry_1,b1,s*512,0,512,512);h+=fnv(b1,512*512);}
   clock_gettime(CLOCK_MONOTONIC,&e);printf("c mc%d 1:1 %.2f ns/cell %llu\n",vs[k],((e.tv_sec-a.tv_sec)*1e9+(e.tv_nsec-a.tv_nsec))/20/512/512,(unsigned long long)h);
 }return 0;}
 for(int m=MC_B1_7;m<=MC_NEWEST;m++)for(int id=-2;id<=260;id++){
  int bits=biomeExists(m,id)|(isOverworld(m,id)<<1)|(isMesa(id)<<2)|(isShallowOcean(id)<<3)|(isDeepOcean(id)<<4)|(isOceanic(id)<<5)|(isSnowy(id)<<6);
  int sim=0;for(int j=0;j<200;j++)sim=sim*31+areSimilar(m,id,j);
  printf("%d %d %d %d %d %d %d\n",m,id,bits,getDimension(id),getMutated(m,id),getCategory(m,id),sim);}
 for(int m=MC_B1_8;m<=MC_1_17;m++)for(int f=0;f<4;f++){
  Generator g;setupGenerator(&g,m,(f&1?LARGE_BIOMES:0)|(f&2?FORCE_OCEAN_VARIANTS:0));
  int e[]={1,4,16,64,256};
  for(int s=0;s<6;s++){uint64_t seed=(uint64_t)s*s*s*0x9E3779B97F4A7C15ULL;applySeed(&g,0,seed);
   for(int a=0;a<5;a++){int*r=A[a];
    for(int k=0;k<5;k++){const Layer*l=getLayerForScale(&g,e[k]);size_t n=getMinLayerCacheSize(l,r[2],r[3]);int*b=calloc(n,4);genArea(l,b,r[0],r[1],r[2],r[3]);
     printf("E %d %d %d %d %d %llu\n",m,f,s,a,e[k],(unsigned long long)fnv(b,r[2]*r[3]));free(b);}
    if(f==0||f==1)for(int i=0;i<L_NUM;i++){Layer*l=&g.ls.layers[i];if(!l->getMap)continue;size_t n=getMinLayerCacheSize(l,r[2],r[3]);int*b=calloc(n,4);genArea(l,b,r[0],r[1],r[2],r[3]);
     printf("L %d %d %d %d %d %d %llu\n",m,f,s,a,i,l->scale,(unsigned long long)fnv(b,r[2]*r[3]));free(b);}
   }}}
 for(int s=0;s<200;s++){uint64_t h=getVoronoiSHA(s*0x9E3779B97F4A7C15ULL);printf("%llu\n",(unsigned long long)h);
  for(int i=0;i<50;i++){int x,y,z;voronoiAccess3D(h,i*7919-100000,i*13-64,-i*104729+3,&x,&y,&z);printf("%d %d %d\n",x,y,z);}}
}
