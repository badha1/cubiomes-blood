#include "features/overworld_fossil.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define G 0x9E3779B97F4A7C15ULL
int main(int c,char**v){int part=atoi(v[1]);
 for(int m=MC_1_13;m<=MC_NEWEST;m++){if(m%8!=part)continue;
  for(int s=0;s<2;s++){uint64_t seed=s*G+12345;TerrainNoise tn;memset(&tn,0,sizeof tn);setupTerrainNoise(&tn,m,0);initTerrainNoise(&tn,seed,0);
   for(int t=0;t<2;t++)for(int x=-120;x<120;x++)for(int z=-120;z<120;z++){StructureSaltConfig sc;int b=m>MC_1_15&&m<MC_1_18?getBiomeAt(&tn.g,4,4*x+2,2,4*z+2):-1;
    if(!getOverworldFossilSalt(t,m,b,&sc))continue;FossilVariant f;memset(&f,0,sizeof f);if(!isViableOverworldFossil(x,z,t,&tn,sc,&f))continue;
    printf("%d %d %d %d %d | %d %d %d %d %d %d %d %d %d\n",m,s,t,x,z,f.pos.x,f.pos.y,f.pos.z,f.rot,f.fossilIndex,f.sx,f.sy,f.sz,f.numOreBlocks);}
  }}}
