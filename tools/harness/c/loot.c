#include "finders.h"
#include "generator.h"
#include "features/village.h"
#include "loot/loot_tables.h"
#include "loot/items.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#define H 1469598103934665603ULL
static uint64_t mx(uint64_t h,uint64_t v){return (h^v)*1099511628211ULL;}
static uint64_t ms(uint64_t h,const char*s){for(;*s;s++)h=mx(h,(unsigned char)*s);return mx(h,255);}
static const char*T[]={"barrels/abandoned_camp_barrel","chests/abandoned_camp_common_chest","chests/abandoned_camp_secret_chest","chests/abandoned_mineshaft","chests/bastion_bridge","chests/bastion_other","chests/buried_treasure","chests/desert_pyramid","chests/end_city_treasure","chests/igloo_chest","chests/jungle_temple","chests/jungle_temple_dispenser","chests/nether_bridge","chests/pillager_outpost","chests/ruined_portal","chests/shipwreck_map","chests/shipwreck_supply","chests/shipwreck_treasure","chests/stronghold_corridor","chests/stronghold_crossing","chests/stronghold_library","chests/trial_chambers/reward","chests/trial_chambers/reward_common","chests/trial_chambers/reward_ominous","chests/trial_chambers/reward_ominous_common","chests/trial_chambers/reward_ominous_rare","chests/trial_chambers/reward_ominous_unique","chests/trial_chambers/reward_rare","chests/trial_chambers/reward_unique","chests/underwater_ruin_big","chests/underwater_ruin_small"};
static void blk(int part){for(int m=MC_1_0;m<=MC_1_14;m++){if(m%8!=part)continue;Generator g;setupGenerator(&g,m,0);
 for(int s=0;s<1500;s++){uint64_t seed=s*0x9E3779B97F4A7C15ULL+12345;applySeed(&g,0,seed);int cx=s*37%400-200,cz=s*91%300-150;static Piece l[1000];int n=getVillagePieces(l,&g,cx,cz);VillageItemStack inv[27];if(m>=MC_1_1&&m<MC_1_14){getVillageBlacksmithInventory(l,n,m,seed,inv);uint64_t h=H;int k=0;for(int i=0;i<27;i++){int a=inv[i].count;if(a){k++;h=mx(mx(ms(h,global_id2item_name(inv[i].type,m)),i),a);}}if(k)printf("b %d %d %d %llu\n",m,s,k,(unsigned long long)h);}}}}
int main(int c,char**v){int p=atoi(v[1]);
 if(p>=8){blk(p-8);return 0;}
 for(int m=MC_1_12;m<=MC_NEWEST;m++){if(m%8!=p)continue;for(int t=0;t<31;t++){fflush(stdout);if(fork()){int w;wait(&w);if(w)fprintf(stderr,"crash %d %s\n",m,T[t]);continue;}const LootTableContext*x;if(!init_loot_table_name(&x,T[t],m))exit(0);
  LootTableState st;for(int k=0;k<3;k++){set_loot_prng_type(&st,k==0?JAVA_RANDOM:XOROSHIRO);uint64_t h=H;int N=k==0?20000:2000;if(k==2)break;
  for(int s=0;s<N;s++){uint64_t seed=s*0x9E3779B97F4A7C15ULL+12345;set_loot_seed(&st,seed);generate_loot(x,&st);h=mx(h,st.generated_item_count);
   for(int i=0;i<st.generated_item_count;i++){ItemStack*q=st.generated_items+i;h=mx(ms(h,get_item_name(x,q->item)),q->count);h=mx(h,q->enchantment_count);for(int e=0;e<q->enchantment_count;e++)h=mx(ms(h,get_enchantment_name(q->enchantments[e].enchantment)),q->enchantments[e].level);if(q->mob_effect.effect==-1)h=mx(h,7);else h=mx(ms(h,MOB_EFFECTS[q->mob_effect.effect].effect_name+10),q->mob_effect.duration);}
   if(s%1000==999)printf("%d %s %d %d %llu\n",m,T[t],k,s,(unsigned long long)h);}}exit(0);}}
}
