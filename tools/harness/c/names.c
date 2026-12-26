#include "util.h"
#include "biomes.h"
#include "finders.h"
#include "features/ore.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define P(...) printf(__VA_ARGS__)
#define N(s) (s?s:"-")
// The same text as in `names.blood`.
#define PARSE_TEXT "plains 0x102030\nMinecraft:Snowy_Taiga_Hills = #a0B0c0\n12: 255, 128, 64\n200 0x010203\nwooded_badlands 1 2 3 ; a comment 4 5\nnothing here\nwindswept_hills 77\nmountains 12 13\nocean 1 2 3 4\n; desert 1 2 3\ndeep frozen_ocean 5 6 7\n\n3 9 9 9 9\n"
int main(int c,char**v){
 for(int m=MC_B1_7;m<=MC_NEWEST;m++){P("%d %s %d\n",m,mc2str(m),str2mc(mc2str(m)));for(int i=-1;i<=256;i++)P("%s ",N(biome2str(m,i)));P("\n");}
 for(int k=0;k<28;k++)P("%s\n",N(struct2str(k)));
 for(int k=0;k<46;k++)P("%s\n",N(ore2str(k)));
 static unsigned char a[256][3];initBiomeColors(a);
 int bi[35];for(int i=0;i<35;i++)bi[i]=i*37%300-20;static unsigned char px[3*35*9];
 for(int q=0;q<3;q++){if(q==1)initBiomeTypeColors(a);if(q==2){initBiomeColors(a);static char buf[]=PARSE_TEXT;P("n %d\n",parseBiomeColors(a,buf));}
  for(int i=0;i<256;i++)P("%d,%d,%d ",a[i][0],a[i][1],a[i][2]);P("\n");
  for(int fl=0;fl<2;fl++){biomesToImage(px,a,bi,7,5,3,fl);for(int i=0;i<sizeof px;i++)P("%d ",px[i]);P("\n");}}
}
