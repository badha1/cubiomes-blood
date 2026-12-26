#include "generator.h"
#include "finders.h"
#include "features/ore.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static uint64_t H;
static void add(uint64_t v){H=(H^v)*1099511628211ULL;}
static void ai(int v){add((uint32_t)v);}
#define HI 1469598103934665603ULL
#define G 0x9E3779B97F4A7C15ULL
int main(int c,char**v){int part=atoi(v[1]);
 for(int m=MC_1_13;m<=MC_NEWEST;m++){if(m%8!=part)continue;
  H=HI;for(int o=0;o<ORE_NUM;o++)for(int b=-1;b<256;b++){if(b>=0&&!biomeExists(m,b))continue;OreConfig oc;int ok=getOreConfig(o,m,b,&oc);ai(ok);if(ok){ai(oc.index);ai(oc.step);ai(oc.size);ai(oc.repeatCount);ai(oc.oreBlock);ai(oc.dim);for(int r=0;r<oc.numReplaceBlocks;r++)add(1);union{float f;uint32_t u;}q={oc.discardChanceOnAirExposure};add(q.u);}if(b>=0)ai(isViableOreBiome(m,o,b));}
  printf("c %d %llu\n",m,(unsigned long long)H);
  for(int d=-1;d<=0;d++)for(int s=0;s<4;s++){uint64_t seed=s*G+s*12345;Generator g;setupGenerator(&g,m,0);applySeed(&g,d,seed);SurfaceNoise sn;initSurfaceNoise(&sn,d,seed,m);
   for(int i=0;i<12;i++){int cx=(i*7919%4001-2000)*(1+i%4*20)*(i>0),cz=(i*104729%3001-1500)*(1+i%4*20)*(i>0);
    int b=getBiomeForOreGen(&g,cx,cz,i*9-40);
    for(int o=0;o<ORE_NUM;o++){OreConfig oc;if(!getOreConfig(o,m,b,&oc)||oc.dim!=d)continue;
     Pos3List l=generateOres(&g,&sn,&oc,cx,cz);H=HI;for(int j=0;j<l.size;j++){ai(l.pos3s[j].x);ai(l.pos3s[j].y);ai(l.pos3s[j].z);}
     printf("o %d %d %d %d %d %d %d %llu\n",m,d,s,i,b,o,l.size,(unsigned long long)H);freePos3List(&l);}}}
 }}
