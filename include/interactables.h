#pragma once
#include "char.h"
#include "item.h"

typedef struct Level Level;

typedef enum {
    PLANT_FIREBLOOM = 0,
    PLANT_ICECAP,
    PLANT_SORROWMOSS,
    PLANT_DREAMWEED,
    PLANT_SUNGRASS,
    PLANT_EARTHROOT,
    PLANT_FADELEAF,
    PLANT_ROTBERRY,
    PLANT_TYPE_COUNT
} PlantType;

#define MAX_LEVEL_PLANTS 8

typedef struct {
    PlantType type;
    int       pos;
} Plant;

static inline int       item_is_seed(ItemType type)  { return type >= ITEM_SEED_FIREBLOOM && type <= ITEM_SEED_ROTBERRY; }
static inline PlantType seed_to_plant(ItemType type)  { return (PlantType)(type - ITEM_SEED_FIREBLOOM); }
static inline ItemType  plant_to_seed(PlantType type) { return (ItemType)(ITEM_SEED_FIREBLOOM + (int)type); }

void interactables_set_depth(int depth);

Plant *level_plant_at(Level *lvl, int cell);
void   level_plant_uproot(Level *lvl, int cell);
int    level_plant_add(Level *lvl, int cell, PlantType type);

void   level_plant_press(Level *lvl, int cell, Char *ch);

int    plant_from_seed(Level *lvl, int cell, ItemType seed_type);


void level_trap_press(Level *lvl, int cell, Char *ch);