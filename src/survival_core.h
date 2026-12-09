#ifndef ARK360_SURVIVAL_CORE_H
#define ARK360_SURVIVAL_CORE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#define SURVIVAL_INVENTORY_SLOTS 30
#define SURVIVAL_HOTBAR_SLOTS 10
#define SURVIVAL_RECIPE_COUNT 11
#define SURVIVAL_CREATURE_COUNT 3
typedef enum { ITEM_NONE=0, ITEM_WOOD, ITEM_STONE, ITEM_FIBER, ITEM_BERRY, ITEM_COAL, ITEM_RAW_MEAT, ITEM_COOKED_MEAT, ITEM_STICK, ITEM_PLANK, ITEM_PICKAXE, ITEM_AXE, ITEM_HAMMER, ITEM_SWORD, ITEM_TORCH, ITEM_CAMPFIRE, ITEM_BENCH, ITEM_FURNACE, ITEM_COUNT } SurvivalItem;
typedef enum { STATION_HAND=0, STATION_BENCH, STATION_FURNACE } SurvivalStation;
typedef struct { uint16_t item,count; } SurvivalStack;
typedef struct { SurvivalStack slots[SURVIVAL_INVENTORY_SLOTS]; uint8_t selected; } SurvivalInventory;
typedef struct { uint16_t item,count; } SurvivalIngredient;
typedef struct { SurvivalIngredient in[2]; SurvivalStack out; uint8_t station; } SurvivalRecipe;
typedef struct { uint16_t health,hunger,thirst,energy; uint32_t tick; } SurvivalVitals;
typedef struct { uint32_t day; uint16_t seconds; bool night; } SurvivalClock;
typedef enum { CREATURE_CAPYBARA=0, CREATURE_RAPTOR, CREATURE_ALPHA_RAPTOR } SurvivalCreatureType;
typedef struct { uint8_t type; float x,z; uint16_t health; uint8_t tame; bool alive,following; } SurvivalCreature;
typedef struct { uint32_t seed,tick; SurvivalVitals vitals; SurvivalClock clock; SurvivalInventory inventory; SurvivalCreature creatures[SURVIVAL_CREATURE_COUNT]; } SurvivalGameState;
typedef struct { int x,y,z; float distance; uint8_t block; bool hit; } SurvivalRayHit;
void survival_init(SurvivalGameState*,uint32_t);
void survival_tick(SurvivalGameState*,bool,bool);
bool survival_add_item(SurvivalInventory*,uint16_t,uint16_t);
bool survival_remove_item(SurvivalInventory*,uint16_t,uint16_t);
bool survival_craft(SurvivalInventory*,uint8_t,uint8_t);
const SurvivalRecipe *survival_recipes(size_t*);
float survival_noise2(float,float,uint32_t);
float survival_terrain_height(float,float,uint32_t);
SurvivalRayHit survival_raycast(const uint8_t*,int,int,int,float,float,float,float,float,float,float);
bool survival_can_mine(uint8_t,uint8_t);
bool survival_tame(SurvivalCreature*,uint8_t);
size_t survival_save_encode(const SurvivalGameState*,uint8_t*,size_t);
bool survival_save_decode(SurvivalGameState*,const uint8_t*,size_t);
size_t survival_rle_encode(const uint8_t*,size_t,uint8_t*,size_t);
bool survival_rle_decode(const uint8_t*,size_t,uint8_t*,size_t);
#endif
