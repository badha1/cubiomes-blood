#include "generator.h"
#include "finders.h"
#include "util.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>
#include <float.h>
typedef unsigned long long ull;
static uint64_t H;
static void add(uint64_t v){H=(H^v)*1099511628211ULL;}
static void ai(int v){add((uint32_t)v);}
static void ad(double d){uint64_t u;memcpy(&u,&d,8);add(u);}
#define HI 1469598103934665603ULL
#define G 0x9E3779B97F4A7C15ULL
static const int SC[]={1,4,16,64,256};
static int cnt;static int visit(void*d,int x,int z,double p){ai(x);ai(z);ad(p);cnt++;return cnt>100000;}
static int ev(Generator*g,int s,int x,int y,int z,void*d){int id=getBiomeAt(g,s,x,y,z);return id==21?-1:id==185?2:id==1||id==4;}
static void filters(int m){
 Generator g;setupGenerator(&g,m,0);
 int n=0,ok=0,ap=0;H=HI;
 for(int i=0;i<4000;i++){
  uint64_t r=(uint64_t)i*G+m;r^=r>>29;r*=0xBF58476D1CE4E5B9ULL;r^=r>>32;
  int req[2],exc[2],any[3];int nr=(r>>1)%3,ne=(r>>3)%4==0?(r>>5)%2+1:0,na=(r>>7)%3==0?3:0;
  int bad=0;int pool[192],np=0;for(int q=0;q<192;q++)if(isOverworld(m,q))pool[np++]=q;
  for(int q=0;q<nr;q++)req[q]=pool[(r>>(9+q*6))%np];
  for(int q=0;q<ne;q++)exc[q]=pool[(r>>(21+q*6))%np];
  for(int q=0;q<na;q++)any[q]=pool[(r>>(33+q*6))%np];
  if(!nr&&!ne&&!na)continue;
  int sc=m>=MC_1_18?1:(r>>51)%5;if(m==MC_B1_7&&sc==0)sc=1;int w=1+(r>>54)%(m>=MC_1_18?12:40)*(sc==0?3:1),h=1+(r>>59)%20;if(m>=MC_1_18&&i>300)break;
  if(m>=MC_1_18&&i%10==0){w=20;h=24;}
  uint64_t seed=r*7;Range R={SC[sc],(int)(i*37%2000)-1000,(int)(i*91%3000)-1500,w,h,m>=MC_1_18?16:0,1};
  BiomeFilter bf;setupBiomeFilter(&bf,m,0,req,nr,exc,ne,any,na);
  int a=checkForBiomes(&g,0,R,0,seed,&bf,0);
  n++;ok+=a;ai(a);
  if(m>=MC_1_7&&m<=MC_1_17){bf.flags|=BF_APPROX;setupBiomeFilter(&bf,m,BF_APPROX,req,nr,exc,ne,any,na);int b=checkForBiomes(&g,0,R,0,seed,&bf,0);ai(b);ap+=b;}
 }
 printf("Q %d %d %d %d %llu\n",m,n,ok,ap,(ull)H);
}
static void centers(int m){
 static const int M[]={1,2,4,5,6,14,21,3,7,24,37,177,175};
 Generator g;setupGenerator(&g,m,0);
 for(int s=0;s<2;s++){applySeed(&g,0,s*G+m);
  for(int q=0;q<13;q++){if(!isOverworld(m,M[q]))continue;if(m>=MC_1_18&&q>6&&q<11&&s)continue;
   for(int t=1;t<=3;t+=2){Range r={m<=MC_B1_7?4:4,-70+s*31,-55,150,110,m>=MC_1_18?16:0,1};Pos p[200];int z[200];
    int n=getBiomeCenters(p,z,200,&g,r,M[q],q%3*10,t,0);H=HI;for(int i=0;i<n;i++){ai(p[i].x);ai(p[i].z);ai(z[i]);}
    printf("T %d %d %d %d %d %llu\n",m,s,M[q],t,n,(ull)H);}
  }}
 if(m>=MC_1_7&&m<=MC_1_17){LayerStack ls;setupLayerStack(&ls,m,0);H=HI;int ok=0;for(int i=0;i<3000;i++){int tc[9]={0};tc[i%5]=i%3;tc[(i/5)%5]=-(i%2);if(i%7==0)tc[6+i%3]=1;int r=checkForTemps(&ls,i*G,i%9-4,i%5-2,2+i%3,3,tc);ok+=r;ai(r);}printf("K %d %d %llu\n",m,ok,(ull)H);}
}
static void climates(int m){
 Generator g;setupGenerator(&g,m,0);
 static const int P[]={NP_TEMPERATURE,NP_HUMIDITY,NP_CONTINENTALNESS,NP_EROSION,NP_WEIRDNESS};
 static const int W[][2]={{5,7},{40,40},{300,200},{1000,1500},{1,3000}};
 for(int s=0;s<3;s++){applySeed(&g,0,s*G);for(int p=0;p<5;p++)for(int w=0;w<5;w++){double a,b;H=HI;cnt=0;int e=getParaRange(&g.bn.climate[P[p]],&a,&b,s*1000-700,w*333-800,W[w][0],W[w][1],0,visit);uint64_t q=H;if(!e){H=HI;ad(a);ad(b);}printf("R %d %d %d %d %d %d %llu %llu\n",m,s,p,w,e,cnt,(ull)q,e?0:(ull)H);}
  for(int i=0;i<40;i++){Range r={4,i*300-5000,i*77,30+i,20+i*2,16,1};double c=(i%10+.5)/10;uint64_t rng;setSeed(&rng,i);int v=monteCarloBiomes(&g,r,&rng,c,i%2?.95:.99,ev,0);printf("M %d %d %d %d %llu\n",m,s,i,v,(ull)rng);}
 }
 H=HI;for(int i=0;i<256;i++){const int*l=getBiomeParaLimits(m,i);if(!l||!isOverworld(m,i))continue;for(int j=0;j<12;j++)ai(l[j]);}printf("L %d %llu\n",m,(ull)H);
 for(int i=0;i<60;i++){int L[6][2];for(int j=0;j<6;j++){int a=(i*7919+j*104729)%20000-10000,b=(i*31+j*77)%5000;L[j][0]=a;L[j][1]=a+b*(1+i%4);}char ids[256];getPossibleBiomesForLimits(ids,m,L);uint64_t a=0,b=0;for(int j=0;j<64;j++){if(ids[j])a|=1ULL<<j;if(ids[128+j])b|=1ULL<<j;}printf("U %d %d %llu %llu\n",m,i,(ull)a,(ull)b);}
}
static void recs(void){for(int i=0;i<400;i++){int w=1+i%13,h=1+i*7%17;int ids[(w+1)*(h+1)];memset(ids,0,sizeof ids);uint64_t r=i*G;int W=w>h?w:h+1;(void)W;
  int full[40*40];memset(full,0,sizeof full);int sx=w,sz=h+1;for(int j=0;j<h;j++)for(int k=0;k<w;k++){r=r*6364136223846793005ULL+1442695040888963407ULL;full[j*sx+k]=(r>>60)<(unsigned)(6+i%9);}
  Pos a={0},b={0};int n=getLargestRec(1,full,sx,sz,&a,&b);printf("X %d %d %d %d %d %d\n",i,n,a.x,a.z,n?b.x-a.x+1:0,n?b.z-a.z+1:0);}}
int main(int c,char**v){int p=atoi(v[1]);if(p==0)recs();for(int m=MC_B1_7;m<=MC_NEWEST;m++){if(m%8!=p)continue;filters(m);centers(m);if(m>=MC_1_18)climates(m);}}
