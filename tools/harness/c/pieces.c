#include "generator.h"
#include "finders.h"
#include "features/end_city.h"
#include "features/fortress.h"
#include "features/mineshaft.h"
#include "features/stronghold.h"
#include "features/village.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
typedef unsigned long long ull;
static uint64_t H;
static void add(uint64_t v){H=(H^v)*1099511628211ULL;}
static void ai(int v){add((uint32_t)v);}
static void as(const char*s){for(;*s;s++)add((uint8_t)*s);}
#define HI 1469598103934665603ULL
#define G 0x9E3779B97F4A7C15ULL
#define N 60000
static Piece P[N];
static int dump;
static void show(const char*w,int m,int k,int i,int n,int boxes,int named){
 H=HI;int ch=0;
 for(int j=0;j<n;j++){Piece*p=P+j;
  if(named)as(p->name);if(k!=19&&k!=26){ai(p->pos.x);ai(p->pos.y);ai(p->pos.z);}
  if(boxes){ai(p->bb0.x);ai(p->bb0.y);ai(p->bb0.z);ai(p->bb1.x);ai(p->bb1.y);ai(p->bb1.z);ai(p->rot);ai(p->depth);}
  if(boxes==2&&k!=18&&!(k==27&&j==0))ai(p->additionalData);
  uint64_t t=0,q=H;
  if(boxes!=3)for(int c=0;c<p->chestCount;c++){ch++;H=HI;as(p->lootTables[c]);ai(p->chestPoses[c].x);ai(p->chestPoses[c].z);add(p->lootSeeds[c]);t+=H;}
  if(dump){printf("  %s %d %d %d box %d %d %d %d %d %d r%d d%d a%d\n",p->name,p->pos.x,p->pos.y,p->pos.z,p->bb0.x,p->bb0.y,p->bb0.z,p->bb1.x,p->bb1.y,p->bb1.z,p->rot,p->depth,p->additionalData);if(boxes!=3)for(int c=0;c<p->chestCount;c++)printf("    %s %d %d %llu\n",p->lootTables[c],p->chestPoses[c].x,p->chestPoses[c].z,(ull)p->lootSeeds[c]);}
  H=q;add(t);}
 printf("%s %d %d %d %d %d %llu\n",w,m,k,i,n,ch,(ull)H);
}
static const int B[]={-1,1,2,3,4,5,6,7,8,9,12,16,21,24,29,30,35,37,44,46,48,129,132,149,155,168,170,171,173,174,177,178,179,180,181,182,184,185,186,187};
int main(int c,char**v){int part=atoi(v[1]);dump=c>2;
 for(int m=MC_B1_7;m<=MC_NEWEST;m++){if(m%8!=part)continue;
  for(int i=0;i<40;i++){uint64_t seed=(uint64_t)i*G*(i%3)+i;int cx=(i*7919%4001-2000)*(1+i%4*20),cz=(i*104729%3001-1500)*(1+i%4*20);
   memset(P,0,sizeof P);if(m>=MC_1_0){int n=getFortressPieces(P,N,m,seed,cx,cz);show("p",m,18,i,n,3,1);}
   if(m>=MC_B1_8){memset(P,0,sizeof P);int n=getStrongholdPieces(P,N,m,seed,cx,cz);show("p",m,27,i,n,3,1);
   memset(P,0,sizeof P);n=getMineshaftPieces(P,N,m,seed,cx,cz);show("p",m,15,i,n,3,1);}
   if(m>=MC_1_9){memset(P,0,sizeof P);int n=getEndCityPieces(P,seed,cx,cz);show("p",m,21,i,n,3,1);}
  }
  if(m>=MC_1_0&&m<MC_1_14){Generator g;setupGenerator(&g,m,0);
   for(int s=0;s<4;s++){uint64_t seed=s*G+s*12345;applySeed(&g,0,seed);
    for(int i=-5;i<5;i++)for(int j=-5;j<5;j++){Pos p;if(!getStructurePos(Village,m,seed,i,j,&p))continue;
     memset(P,0,sizeof P);int n=getVillagePieces(P,&g,p.x>>4,p.z>>4);show("v",m,s,i*10+j,n,3,1);}}}
  for(int k=1;k<=Stronghold;k++){
   StructureConfig sc;if(k!=Stronghold&&!getStructureConfig(k,m,&sc))continue;
   if(k==Village||k==Mansion||k==Monument)continue;
   int simulated=k==Fortress||k==Mineshaft||k==End_City||k==Stronghold;
   for(int b=0;b<(simulated||k==Bastion?1:(int)(sizeof B/sizeof*B));b++)for(int i=0;i<40;i++){
    uint64_t seed=(uint64_t)i*G*(i%3)+i;int x=(i*7919%4001-2000)*16*(1+i%4*20)+(i&15),z=(i*104729%3001-1500)*16*(1+i%4*20)+(i*5&15);
    StructureVariant sv;memset(&sv,0,sizeof sv);StructureSaltConfig dummy;
    int hv=getVariant(&sv,k,m,seed,x,z,B[b]);
    if(!simulated&&k!=Treasure&&!hv&&k!=Swamp_Hut)continue;
    StructureSaltConfig sa;if(k!=Swamp_Hut&&!getStructureSaltConfig(k,m,hv?sv.biome:B[b],&sa))continue;
    memset(P,0,(simulated?N:200)*sizeof*P);
    int n=getStructurePieces(P,N,k,sa,&sv,m,seed,x,z);if(n<=0)continue;
    show("s",m,k,i+b*100,n,simulated?2:0,k!=Abandoned_Camp);
   }}
 }
}
