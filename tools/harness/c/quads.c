#include "quadbase.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define G 0x9E3779B97F4A7C15ULL
#define P(...) printf(__VA_ARGS__)
static unsigned fb(float f){unsigned u;memcpy(&u,&f,4);return u;}
static int chk(uint64_t s,void*d){return isQuadBase(*(StructureConfig*)d,s,128)>0;}
int main(int c,char**v){int part=atoi(v[1]);StructureConfig sc;
 if(part==0){getStructureConfig(Swamp_Hut,MC_1_21,&sc);
  for(int l=0;low20QuadFeature24Point128[l];l++)for(uint64_t i=0;i<200000;i++){uint64_t s=((i*G>>36)<<20)|((low20QuadFeature24Point128[l]-sc.salt)&0xfffff);
   float r=isQuadBase(sc,s,128);if(r>0)P("%d %llu %u %d\n",l,s,fb(r),(int)isQuadBaseFeature24Classic(sc,s));}}
 if(part==1||part==2){int vs[]={MC_1_12,MC_1_15,MC_1_17,MC_1_21,MC_26_4};int rad[]={100,128,200,256};
  for(int k=0;k<27;k++){if(k%2!=part-1||k==14||k==15||k==16||k==17||k==20||k==22||k==23)continue;for(int m=0;m<5;m++){if(!getStructureConfig(k,vs[m],&sc))continue;
   for(int q=0;q<4;q++){uint64_t n=0,H=1469598103934665603ULL;for(uint64_t i=0;i<300000;i++){uint64_t s=(i*G)>>16;float r=isQuadBase(sc,s,rad[q]);if(r>0){n++;H=(H^s)*1099511628211ULL;H=(H^fb(r))*1099511628211ULL;}}
    P("%d %d %d %llu %llu\n",k,m,q,n,H);}}}}
 if(part==3){getStructureConfig(Swamp_Hut,MC_1_21,&sc);static Pos o[1000];static const uint64_t l16[]={0x3f18,0x9a0a,0};
  for(uint64_t s=0;s<20;s++){int n=scanForQuads(sc,128,s*G&MASK48,low20QuadFeature24Point128,20,sc.salt,-3000+(int)s*50,-2000,4000,3000,o,s%4==3?5:1000);
   P("S %llu %d\n",s,n);for(int i=0;i<n;i++)P("%d %d\n",o[i].x,o[i].z);
   n=scanForQuads(sc,200,s*G&MASK48,l16,16,sc.salt,-300,-200,400,3000,o,1000);P("T %llu %d\n",s,n);for(int i=0;i<n;i++)P("%d %d\n",o[i].x,o[i].z);}
  for(int i=0;i<1<<20;i++){int t=getQuadHutCst(i);if(t)P("c %x %d\n",i,t);}}
 if(part==6){getStructureConfig(Swamp_Hut,MC_1_21,&sc);static Pos o[1000];uint64_t q[]={26102803108ULL,28136865807766ULL,56326584085156ULL,84451739656358ULL,112575450987926ULL,140592933855398ULL,168891635556518ULL,197045345921700ULL,225239158565540ULL,253277711706788ULL};static const uint64_t l16[]={0x3f18,0x9a0a,0x751a,0x520a,0};
  for(int i=0;i<10;i++){uint64_t s=moveStructure(q[i],i*77-300,i*31-100);
   for(int k=0;k<2;k++){int n=k?scanForQuads(sc,200,s,l16,16,sc.salt,-300,-200,700,500,o,1000):scanForQuads(sc,128,s,low20QuadFeature24Point128,20,sc.salt,-3000,-2000,6000,4000,o,1000);
   P("Q %d %d %d\n",i,k,n);for(int j=0;j<n;j++)P("%d %d\n",o[j].x,o[j].z);}}}
 if(part==4){int sz[4][3]={{8,8,10},{8,51,10},{72,54,72},{58,23,58}};
  for(int i=0;i<400;i++){int*a=sz[i%4];Pos p[4];int spread=i%4>1?(60+i%50):(100+i%120);uint64_t h=(i+1)*G;
   for(int j=0;j<4;j++){h=(h^(h>>29))*G;p[j].x=(int)(h>>40)%40+(j&1?spread:0)-7000*(i%3);p[j].z=(int)((h>>20)&0xfffff)%40+(j&2?spread:0)-5000;}
   int n=-1;Pos r=getOptimalAfk(p,a[0],a[1],a[2],&n);P("%d %d %d %d\n",i,r.x,r.z,n);}}
 if(part==5){getStructureConfig(Swamp_Hut,MC_1_21,&sc);uint64_t low[8];int n=0;for(;low20QuadIdeal[n];n++)low[n]=(low20QuadIdeal[n]-sc.salt)&0xfffff;low[n]=0;
  for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)if(low[j]<low[i]){uint64_t t=low[i];low[i]=low[j];low[j]=t;}
  uint64_t*b,l;searchAll48(&b,&l,NULL,10,low,20,chk,&sc,NULL);for(uint64_t i=0;i<l;i++)P("%llu\n",b[i]);}
}
