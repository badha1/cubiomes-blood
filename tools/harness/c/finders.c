#include "generator.h"
#include "finders.h"
#include "util.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <pthread.h>
typedef unsigned long long ull;int areBiomesViable(const Generator*,int,int,int,int,uint64_t,uint64_t,int);
static uint64_t H;
static void add(uint64_t v){H=(H^v)*1099511628211ULL;}
static void ai(int v){add((uint32_t)v);}
#define G 0x9E3779B97F4A7C15ULL
int main(int c,char**v){
 int part=c>1?atoi(v[1]):-1;
 if(part<0||part==0){
 for(int m=MC_B1_7;m<=MC_NEWEST;m++)for(int k=0;k<=Stronghold;k++){
  StructureConfig sc;int ok=getStructureConfig(k,m,&sc);
  if(!ok){printf("C %d %d -\n",m,k);continue;}
  printf("C %d %d %d %d %d %d\n",m,k,sc.salt,sc.regionSize,sc.chunkRange,sc.dim);
  if(k==Stronghold)continue;
  for(int s=0;s<3;s++){H=1469598103934665603ULL;int n=0;uint64_t seed=(uint64_t)s*s*G+s;
   for(int i=-25;i<25;i++)for(int j=-25;j<25;j++){Pos p;if(getStructurePos(k,m,seed,i*(s*s*40+1),j,&p)){n++;ai(p.x);ai(p.z);}}
   printf("P %d %d %d %d %llu\n",m,k,s,n,(ull)H);}
 }
 int sk[]={Abandoned_Camp,Treasure,Bastion,Desert_Pyramid,Igloo,Ocean_Ruin,Jungle_Pyramid,Outpost,Shipwreck,Ruined_Portal,Stronghold,Mineshaft,Ruined_Portal_N,Fortress,Nether_Fossil,End_City};
 for(int m=MC_B1_7;m<=MC_NEWEST;m++)for(int k=0;k<16;k++){H=1469598103934665603ULL;
  for(int b=0;b<200;b++){StructureSaltConfig q;if(getStructureSaltConfig(sk[k],m,b,&q)){ai(q.generationStep);ai(q.decoratorIndex);}else ai(-1);}
  printf("S %d %d %llu\n",m,k,(ull)H);}
 H=0;for(int i=0;i<4000;i++)ai(isSlimeChunk(i*G,i*37-9000,i*-91+77));printf("slime %llu\n",(ull)H);
 H=0;for(int i=0;i<4000;i++){add(getShadow(i*G));add(moveStructure(i*G,i-300,i*5));add(chunkGenerateRnd(i*G,i*3-900,-i));}printf("seeds %llu\n",(ull)H);
 for(int m=MC_1_9;m<=MC_NEWEST;m++)for(int s=0;s<3;s++){uint64_t seed=(uint64_t)s*G;H=0;int n=0;
  if(m>=MC_1_13)for(int i=0;i<2500;i++){EndIsland e[2];int q=getEndIslands(e,m,seed,i%50+60,i/50-80);n+=q;ai(q);while(q-->0){ai(e[q].x);ai(e[q].y);ai(e[q].z);ai(e[q].r);}}
  printf("E %d %d %d %llu\n",m,s,n,(ull)H);
  Pos f[20];getFixedEndGateways(m,seed,f);H=0;for(int i=0;i<20;i++){ai(f[i].x);ai(f[i].z);}printf("F %llu\n",(ull)H);
  if(m<MC_1_13)continue;
  EndNoise en;setEndSeed(&en,m,seed);SurfaceNoise sn;initSurfaceNoise(&sn,DIM_END,seed,m);
  for(int sl=1;sl<=8;sl*=2){float y[30*20]={0};mapEndIslandHeight(y,&en,seed,-1600/sl,2100/sl-3,30,20,sl);H=0;for(int i=0;i<600;i++)ai((int)(y[i]*8));printf("Y %d %llu\n",sl,(ull)H);}
  H=0;n=0;for(int i=0;i<300;i++){int e=isEndChunkEmpty(&en,&sn,seed,i%20+70,i/20-60);n+=e;ai(e);}printf("X %d %llu\n",n,(ull)H);
  for(int i=0;i<4;i++){Pos d;Pos ch=getLinkedGatewayChunk(&en,&sn,seed,f[i],&d);Pos p=getLinkedGatewayPos(&en,&sn,seed,f[i]);printf("L %d %d %d %d %d %d\n",ch.x,ch.z,d.x,d.z,p.x,p.z);}
 }}
 for(int m=MC_B1_8;m<=MC_NEWEST;m++){if(part>=0&&part!=1+m%6)continue;
  for(int s=0;s<3;s++){uint64_t seed=(uint64_t)s*G+s;
  Generator g;setupGenerator(&g,m,0);applySeed(&g,0,seed);
  StrongholdIter sh;Pos a=initFirstStronghold(&sh,m,seed);printf("A %d %d %d %d\n",m,s,a.x,a.z);
  for(int i=0;i<(s==0&&m%5==0?128:12);i++){int r=nextStronghold(&sh,&g);printf("H %d %d %d %d %d %d %d\n",m,i,sh.pos.x,sh.pos.z,sh.nextapprox.x,sh.nextapprox.z,r);if(r<=1)break;}
  if(m>MC_1_19_2){H=0;initFirstStronghold(&sh,m,seed);for(int i=0;i<128;i++){nextStronghold(&sh,0);ai(sh.pos.x);ai(sh.pos.z);}printf("N %llu\n",(ull)H);}
  Pos e=estimateSpawn(&g,0),p=getSpawn(&g);printf("W %d %d %d %d %d %d\n",m,s,e.x,e.z,p.x,p.z);
  uint64_t rng;setSeed(&rng,seed);int pa=0;Pos lb=locateBiome(&g,500*s,30,-900,200,(1ULL<<plains)|(1ULL<<forest)|(1ULL<<river),0,&rng,&pa);printf("B %d %d %d\n",lb.x,lb.z,m>=MC_1_18||1?pa:0);
  H=0;for(int i=0;i<40;i++)ai(areBiomesViable(&g,i*91-1500,63,i*-57,10+i%30,(1ULL<<plains)|(1ULL<<forest)|(1ULL<<river)|(1ULL<<ocean)|(1ULL<<deep_ocean),0,i%2));printf("V %llu\n",(ull)H);
  }
  if(m>=MC_1_18){OreVeinParameters o;for(int s=0;s<3;s++){initOreVeinNoise(&o,s*G,m);int n[40]={0};H=0;for(int i=0;i<60000;i++){int b=getOreVeinBlockAt(i%200*3-900,i%113-62,i/97*5,&o);n[b+1]++;ai(b);}printf("O %d %llu",m,(ull)H);for(int i=1;i<40;i++)if(n[i])printf(" %d:%d",i-1,n[i]);puts("");}}
 }
}
