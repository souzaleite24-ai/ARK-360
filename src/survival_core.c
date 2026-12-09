#include "survival_core.h"
#include <math.h>
#include <string.h>
static const SurvivalRecipe recipes[SURVIVAL_RECIPE_COUNT]={
 {{{ITEM_WOOD,1},{ITEM_NONE,0}},{ITEM_STICK,4},STATION_HAND},
 {{{ITEM_WOOD,2},{ITEM_NONE,0}},{ITEM_PLANK,4},STATION_HAND},
 {{{ITEM_STICK,2},{ITEM_STONE,3}},{ITEM_PICKAXE,1},STATION_HAND},
 {{{ITEM_STICK,2},{ITEM_STONE,3}},{ITEM_AXE,1},STATION_HAND},
 {{{ITEM_STICK,2},{ITEM_STONE,4}},{ITEM_HAMMER,1},STATION_HAND},
 {{{ITEM_STICK,2},{ITEM_STONE,2}},{ITEM_SWORD,1},STATION_HAND},
 {{{ITEM_STICK,1},{ITEM_COAL,1}},{ITEM_TORCH,4},STATION_HAND},
 {{{ITEM_WOOD,5},{ITEM_STONE,3}},{ITEM_CAMPFIRE,1},STATION_HAND},
 {{{ITEM_WOOD,8},{ITEM_STONE,2}},{ITEM_BENCH,1},STATION_HAND},
 {{{ITEM_STONE,8},{ITEM_COAL,2}},{ITEM_FURNACE,1},STATION_BENCH},
 {{{ITEM_RAW_MEAT,1},{ITEM_COAL,1}},{ITEM_COOKED_MEAT,1},STATION_FURNACE}
};
static uint32_t hash2(int x,int z,uint32_t seed){uint32_t h=seed^(uint32_t)x*0x8da6b343u^(uint32_t)z*0xd8163841u;h^=h>>16;h*=0x7feb352du;h^=h>>15;h*=0x846ca68bu;h^=h>>16;return h;}
static float smooth(float t){return t*t*(3.0f-2.0f*t);}
static float value_noise(int x,int z,uint32_t seed){return (float)(hash2(x,z,seed)&0xffffu)/32767.5f-1.0f;}
float survival_noise2(float x,float z,uint32_t seed){int ix=(int)x,iz=(int)z;float fx=smooth(x-(float)ix),fz=smooth(z-(float)iz);float a=value_noise(ix,iz,seed),b=value_noise(ix+1,iz,seed),c=value_noise(ix,iz+1,seed),d=value_noise(ix+1,iz+1,seed);float ab=a+(b-a)*fx,cd=c+(d-c)*fx;return ab+(cd-ab)*fz;}
float survival_terrain_height(float x,float z,uint32_t seed){float total=0,amp=1,freq=.035f,norm=0;for(int i=0;i<5;i++){total+=survival_noise2(x*freq,z*freq,seed+(uint32_t)i*1013u)*amp;norm+=amp;amp*=.5f;freq*=2;}return total/(norm?norm:1)*12;}
void survival_init(SurvivalGameState*s,uint32_t seed){memset(s,0,sizeof(*s));s->seed=seed;s->vitals.health=s->vitals.hunger=s->vitals.thirst=s->vitals.energy=100;s->clock.day=1;s->creatures[0]=(SurvivalCreature){CREATURE_CAPYBARA,5,4,35,0,true,false};s->creatures[1]=(SurvivalCreature){CREATURE_RAPTOR,-8,6,70,0,true,false};s->creatures[2]=(SurvivalCreature){CREATURE_ALPHA_RAPTOR,12,-10,220,0,true,false};}
void survival_tick(SurvivalGameState*s,bool moving,bool sprinting){s->tick++;s->vitals.tick++;if(s->vitals.tick%1800u==0&&s->vitals.hunger)s->vitals.hunger--;if(s->vitals.tick%1500u==0&&s->vitals.thirst)s->vitals.thirst--;if(moving&&sprinting&&s->vitals.tick%45u==0&&s->vitals.energy)s->vitals.energy--;else if(!moving&&s->vitals.tick%30u==0&&s->vitals.energy<100)s->vitals.energy++;if((!s->vitals.hunger||!s->vitals.thirst)&&s->vitals.tick%300u==0&&s->vitals.health)s->vitals.health--;if(s->tick%60u==0u&&++s->clock.seconds>=480u){s->clock.seconds=0;s->clock.day++;}s->clock.night=s->clock.seconds>=300u||s->clock.seconds<60u;}
bool survival_add_item(SurvivalInventory*i,uint16_t item,uint16_t count){if(!i||item==ITEM_NONE||item>=ITEM_COUNT||!count||count>999)return false;for(int n=0;n<SURVIVAL_INVENTORY_SLOTS;n++)if(i->slots[n].item==item&&i->slots[n].count<=999-count){i->slots[n].count+=count;return true;}for(int n=0;n<SURVIVAL_INVENTORY_SLOTS;n++)if(i->slots[n].item==ITEM_NONE){i->slots[n].item=item;i->slots[n].count=count;return true;}return false;}
bool survival_remove_item(SurvivalInventory*i,uint16_t item,uint16_t count){if(!i||!count)return false;uint32_t total=0;for(int n=0;n<SURVIVAL_INVENTORY_SLOTS;n++)if(i->slots[n].item==item)total+=i->slots[n].count;if(total<count)return false;for(int n=0;n<SURVIVAL_INVENTORY_SLOTS&&count;n++)if(i->slots[n].item==item){uint16_t take=i->slots[n].count<count?i->slots[n].count:count;i->slots[n].count-=take;count-=take;if(!i->slots[n].count)i->slots[n].item=ITEM_NONE;}return true;}
static bool has_item(const SurvivalInventory*i,uint16_t item,uint16_t count){uint32_t total=0;for(int n=0;n<SURVIVAL_INVENTORY_SLOTS;n++)if(i->slots[n].item==item)total+=i->slots[n].count;return total>=count;}
bool survival_craft(SurvivalInventory*i,uint8_t recipe,uint8_t station){if(!i||recipe>=SURVIVAL_RECIPE_COUNT)return false;const SurvivalRecipe*r=&recipes[recipe];if(station<r->station)return false;for(int n=0;n<2;n++)if(r->in[n].count&&!has_item(i,r->in[n].item,r->in[n].count))return false;if(!survival_add_item(i,r->out.item,r->out.count))return false;for(int n=0;n<2;n++)if(r->in[n].count)survival_remove_item(i,r->in[n].item,r->in[n].count);return true;}
const SurvivalRecipe*survival_recipes(size_t*n){if(n)*n=SURVIVAL_RECIPE_COUNT;return recipes;}
bool survival_can_mine(uint8_t block,uint8_t tier){static const uint8_t req[]={0,0,0,0,1,1,2,2,3};return block<sizeof(req)&&tier>=req[block];}
bool survival_tame(SurvivalCreature*c,uint8_t quality){if(!c||!c->alive||c->type==CREATURE_ALPHA_RAPTOR||c->tame>=100)return false;uint16_t v=(uint16_t)c->tame+(uint16_t)quality*5u;c->tame=(uint8_t)(v>100?100:v);if(c->tame>=100)c->following=true;return true;}
SurvivalRayHit survival_raycast(const uint8_t*v,int sx,int sy,int sz,float ox,float oy,float oz,float dx,float dy,float dz,float maxd){SurvivalRayHit h={0,0,0,maxd,0,false};if(!v||sx<=0||sy<=0||sz<=0)return h;float len=sqrtf(dx*dx+dy*dy+dz*dz);if(len<.000001f)return h;dx/=len;dy/=len;dz/=len;int x=(int)ox,y=(int)oy,z=(int)oz,ax=dx>0?1:-1,ay=dy>0?1:-1,az=dz>0?1:-1;float ddx=dx==0?1e30f:(float)ax/dx,ddy=dy==0?1e30f:(float)ay/dy,ddz=dz==0?1e30f:(float)az/dz;float tx=dx==0?1e30f:((dx>0?x+1:x)-ox)/dx,ty=dy==0?1e30f:((dy>0?y+1:y)-oy)/dy,tz=dz==0?1e30f:((dz>0?z+1:z)-oz)/dz,dist=0;for(int step=0;step<512&&dist<=maxd;step++){if(x>=0&&x<sx&&y>=0&&y<sy&&z>=0&&z<sz){uint8_t b=v[(y*sz+z)*sx+x];if(b){h.x=x;h.y=y;h.z=z;h.distance=dist;h.block=b;h.hit=true;return h;}}if(tx<ty){if(tx<tz){x+=ax;dist=tx;tx+=ddx;}else{z+=az;dist=tz;tz+=ddz;}}else if(ty<tz){y+=ay;dist=ty;ty+=ddy;}else{z+=az;dist=tz;tz+=ddz;}}return h;}
size_t survival_save_encode(const SurvivalGameState*s,uint8_t*out,size_t cap){size_t n=sizeof(*s)+8u;if(!s||!out||cap<n)return 0;out[0]='A';out[1]='3';out[2]='6';out[3]='0';out[4]=1;out[5]=0;out[6]=(uint8_t)(sizeof(*s)&255);out[7]=(uint8_t)(sizeof(*s)>>8);memcpy(out+8,s,sizeof(*s));return n;}
bool survival_save_decode(SurvivalGameState*s,const uint8_t*d,size_t n){if(!s||!d||n!=sizeof(*s)+8u||d[0]!='A'||d[1]!='3'||d[2]!='6'||d[3]!='0'||d[4]!=1)return false;uint16_t len=(uint16_t)d[6]|((uint16_t)d[7]<<8);if(len!=sizeof(*s))return false;memcpy(s,d+8,sizeof(*s));return true;}
size_t survival_rle_encode(const uint8_t*s,size_t n,uint8_t*d,size_t cap){if(!s||!d)return 0;size_t i=0,o=0;while(i<n){size_t run=1;while(i+run<n&&s[i+run]==s[i]&&run<255)run++;if(o+2>cap)return 0;d[o++]=(uint8_t)run;d[o++]=s[i];i+=run;}return o;}
bool survival_rle_decode(const uint8_t*s,size_t n,uint8_t*d,size_t cap){if(!s||!d||(n&1u))return false;size_t o=0;for(size_t i=0;i<n;i+=2){if(!s[i]||o+s[i]>cap)return false;memset(d+o,s[i+1],s[i]);o+=s[i];}return o==cap;}
