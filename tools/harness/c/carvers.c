#include "carver.h"
#include "generator.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static uint64_t H;
static void ai(int v){H=(H^(uint32_t)v)*1099511628211ULL;}
#define HI 1469598103934665603ULL
#define G 0x9E3779B97F4A7C15ULL
int main(int c,char**v){int part=atoi(v[1]);
 for(int m=MC_1_13;m<=MC_NEWEST;m++){if(m%8!=part)continue;
  Generator g;setupGenerator(&g,m,0);
  for(int s=0;s<3;s++){uint64_t seed=s*G+12345;applySeed(&g,0,seed);
   for(int i=0;i<30;i++){int cx=(i*7919%4001-2000)*(1+i%4*20)*(i>0),cz=(i*104729%3001-1500)*(1+i%4*20)*(i>0);
    static int b[17][17];Range r={16,cx-8,cz-8,17,17,0,0};int*cache=allocCache(&g,r);genBiomes(&g,cache,r);memcpy(b,cache,sizeof b);free(cache);
    int bc=getBiomeAt(&g,4,cx<<2,0,cz<<2);
    for(int k=0;k<7;k++){Pos3List l;createPos3List(&l,1024);uint64_t rnd;int st;
     if(k<2){CanyonCarverConfig cc;if(!getCanyonCarverConfig(k,m,&cc))continue;st=checkCanyonStart(seed,cx,cz,&cc,&rnd);carveCanyon(seed,m,cx,cz,&cc,k,b,&l);}
     else{CaveCarverConfig cc;if(!getCaveCarverConfig(k-2,m,bc,&cc))continue;st=checkCaveStart(seed,cx,cz,&cc,&rnd);carveCave(seed,m,cx,cz,&cc,k-2,b,&l);}
     H=HI;for(int j=0;j<l.size;j++){ai(l.pos3s[j].x);ai(l.pos3s[j].y);ai(l.pos3s[j].z);}
     printf("%d %d %d %d %d %d %llu\n",m,s,i,k,st!=0,l.size,(unsigned long long)H);freePos3List(&l);}
   }}}}
