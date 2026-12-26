#include "generator.h"
#include "finders.h"
#include "util.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
typedef unsigned long long ull;
static uint64_t H;
static void add(uint64_t v){H=(H^v)*1099511628211ULL;}
static void ai(int v){add((uint32_t)v);}
#define HI 1469598103934665603ULL
#define G 0x9E3779B97F4A7C15ULL
static const int B[]={-1,1,2,3,4,5,6,7,8,9,12,16,21,24,29,30,35,37,44,46,48,129,132,149,155,168,170,171,173,174,177,178,179,180,181,182,184,185,186};
static void variants(void){
 for(int m=MC_B1_7;m<=MC_NEWEST;m++)for(int k=0;k<Stronghold;k++){
  StructureConfig sc;if(!getStructureConfig(k,m,&sc))continue;
  H=HI;int n=0;
  for(int b=0;b<(int)(sizeof B/sizeof*B);b++)for(int i=0;i<60;i++){
   uint64_t seed=(uint64_t)i*G*(i%3)+i;int x=(i*7919%4001-2000)*16*(1+i%4*20)+(i&15),z=(i*104729%3001-1500)*16*(1+i%4*20)+(i*5&15);
   StructureVariant v;memset(&v,0,sizeof v);
   if(!getVariant(&v,k,m,seed,x,z,B[b])){ai(-1);continue;}
   n++;ai(v.abandoned);ai(v.giant);ai(v.underground);ai(v.airpocket);ai(v.basement);ai(v.cracked);ai(v.size);ai(v.start);ai(v.biome);ai(v.rotation);ai(v.mirror);ai(v.x);ai(v.y);ai(v.z);ai(v.sx);ai(v.sy);ai(v.sz);
  }
  printf("V %d %d %d %llu\n",m,k,n,(ull)H);
 }
 for(int m=MC_B1_8;m<MC_1_14;m++){H=HI;for(int i=0;i<2000;i++){int h[HOUSE_NUM];uint64_t s=getHouseList(h,m,(uint64_t)i*G,i*13-9000,i*-7+500);for(int j=0;j<HOUSE_NUM;j++)ai(h[j]);add(s);}printf("H %d %llu\n",m,(ull)H);}
}
static void tables(void){
 static const int L[]={14,19,20,21,22,24,25,29,30,33,34,35,47,48,55,56};
 for(int m=MC_B1_7;m<=MC_NEWEST;m++){
  for(int k=1;k<Stronghold;k++){StructureConfig sc;if(k==End_Island||k==Geode||!getStructureConfig(k,m,&sc))continue;H=HI;for(int b=-1;b<200;b++)ai(!!isViableFeatureBiome(m,k,b));printf("F %d %d %llu\n",m,k,(ull)H);}
  if(m<=MC_B1_7||m>=MC_1_18){uint64_t a=0,b=0;getAvailableBiomes(&a,&b,L_VORONOI_1,m,0);printf("A %d %llu %llu\n",m,(ull)a,(ull)b);continue;}
  for(int l=0;l<16;l++)for(int f=0;f<2;f++){if(L[l]>=21&&L[l]!=48&&!canBiomeGenerate(L[l],m,0,1))continue;uint32_t fl=f?FORCE_OCEAN_VARIANTS:0;
   uint64_t a=0,b=0;for(int i=0;i<256;i++)if(canBiomeGenerate(L[l],m,fl,i)){if(i<64)a|=1ULL<<i;else if(i>=128&&i<192)b|=1ULL<<(i-128);}
   printf("B %d %d %d %llu %llu\n",m,L[l],f,(ull)a,(ull)b);
   H=HI;for(int i=0;i<200;i++)for(int s=0;s<2;s++){if(s&&(i>5||l>2))continue;a=b=0;genPotential(&a,&b,L[l],m,fl,i|(s?0xf00:0));add(a);add(b);}
   printf("P %d %d %d %llu\n",m,L[l],f,(ull)H);}
 }
}
static void viable(int part,int parts){
 for(int m=MC_B1_8;m<=MC_NEWEST;m++){if(m%parts!=part)continue;
  Generator g;setupGenerator(&g,m,0);
  for(int s=0;s<3;s++){uint64_t seed=(uint64_t)s*s*G+s*12345;
   for(int k=1;k<Stronghold;k++){
    StructureConfig sc;if(!getStructureConfig(k,m,&sc))continue;
    if(sc.dim==1&&m<MC_1_0)continue;
    applySeed(&g,sc.dim,seed);
    int R=sc.regionSize==1?(k==End_Island?0:14):7;if(k==Monument||k==Mansion)R=8;
    H=HI;int n=0,ok=0,tn=0;
    for(int i=-R;i<R;i++)for(int j=-R;j<R;j++){Pos p;
     if(!getStructurePos(k,m,seed,i,j,&p))continue;n++;
     int v=isViableStructurePos(k,&g,p.x,p.z,0);
     if(k==Village){ai(v);for(int q=1;q<=5;q+=1){int w=q==3?35:q==4?12:q;ai(isViableStructurePos(k,&g,p.x,p.z,w));}}else ai(!!v);
     ok+=!!v;
     int t=isViableStructureTerrain(k,&g,p.x,p.z);
     if(k==Desert_Pyramid||k==Jungle_Temple||k==Mansion){ai(!!t);tn+=!!t;}
    }
    printf("W %d %d %d %d %d %d %llu\n",m,s,k,n,ok,tn,(ull)H);
   }
   if(m>=MC_1_9){applySeed(&g,1,seed);SurfaceNoise sn;initSurfaceNoise(&sn,1,seed,m);H=HI;int n=0;
    for(int i=0;i<900;i++){int x=(i%30-15)*16*20+1000,z=(i/30-15)*16*20-800;int h=isViableEndCityTerrain(&g,&sn,x,z);n+=!!h;ai(h);}
    printf("E %d %d %d %llu\n",m,s,n,(ull)H);}
   if(m>=MC_1_16_1){BlendedNoise bn;initBlendedNoise(&bn,seed,-1,m);H=HI;int n=0,q=0;
    for(int i=0;i<900;i++){StructureVariant v;int cx=i*31-14000,cz=i*-17+7000;getVariant(&v,Nether_Fossil,m,seed,cx*16,cz*16,-1);
     int r=isViableNetherFossilTerrain(cx,cz,&v,&bn,m);ai(r?v.y:0);n+=r;int h=netherFossilHasGhast(cx,cz,seed,&v);if(r){ai(h);q+=h;}}
    printf("N %d %d %d %d %llu\n",m,s,n,q,(ull)H);}
  }}
}
int main(int c,char**v){int p=atoi(v[1]);if(p==0)variants();else if(p==1)tables();else viable(p-2,8);}
