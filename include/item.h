#pragma once
#include "item_db.h"
#include "common.h"
#include "rng.h"

static inline const char *item_name(ItemType t) {
    return (t >= 0 && t < ITEM_TYPE_COUNT) ? ITEM_DB[t].name : "unknown item";
}

typedef struct {
   ItemType type;
   int      quantity;

   int8_t  level;
   uint8_t level_known;
   uint8_t cursed;
   uint8_t cursed_known;
   int16_t durability;

   int8_t  charges;
   
   uint8_t usages_to_id;
} ItemStack;

typedef enum {
    HEAP_NORMAL,
    HEAP_FOR_SALE,
    HEAP_CHEST,
    HEAP_LOCKED_CHEST,
    HEAP_CRYSTAL_CHEST,
    HEAP_TOMB,
    HEAP_SKELETON,
    HEAP_MIMIC,
    HEAP_HIDDEN
} HeapType;

#define MAX_HEAP_ITEMS 16

typedef struct {
    HeapType  type;
    ItemStack items[MAX_HEAP_ITEMS];

    int       count;
    int       pos;
    uint8_t   active;
} Heap;

#define MAX_LEVEL_ITEMS 24 //todo mb need bigger numbers for those two???
#define MAX_ITEMS_TO_SPAWN 8

#define BACKPACK_SLOTS   19
#define GOLD_SLOT        BACKPACK_SLOTS
#define MAX_INVENTORY    (BACKPACK_SLOTS + 1)

void item_status_reset(void);
void item_status_know(ItemType type);
int item_status_is_known(ItemType type);

int heap_sprite_cell(const Heap *h, uint8_t *out_col, uint8_t *out_row);
void item_display_sprite(ItemType type, uint8_t *out_col, uint8_t *out_row);
const char *item_display_name(const ItemStack *stack, char *buf, size_t bufsz);
const char *item_display_desc(const ItemStack *stack);

#define ITEM_DURABILITY_WARN_NUM 1
#define ITEM_DURABILITY_WARN_DEN 6

#define ITEM_WAND_USAGES_TO_KNOW 40
#define ITEM_ARMOR_USAGES_TO_KNOW 10 
#define ITEM_WEAPON_USAGES_TO_KNOW 20 
#define ITEM_RING_TICKS_TO_KNOW 200 

typedef enum {
    ITEM_USE_OK = 0,          /* nothing notable happened                    */
    ITEM_USE_WARN_BREAKING,   /* durability just crossed the low threshold   */
    ITEM_USE_BROKE            /* durability just hit 0 this call             */
} ItemUseResult;
 
static inline int item_is_broken(const ItemStack *s) {
    return s->durability <= 0;
}
static inline int item_effective_level(const ItemStack *s) {
    return item_is_broken(s) ? 0 : s->level;
}
static inline int item_visibly_upgraded(const ItemStack *s) {
    return s->level_known ? s->level : 0;
}
static inline int item_visibly_cursed(const ItemStack *s) {
    return s->cursed && s->cursed_known;
}
static inline int item_visibly_broken(const ItemStack *s) {
    return s->level_known && item_is_broken(s);
}
static inline int item_is_identified(const ItemStack *s) {
    return s->level_known && s->cursed_known;
}

static inline ItemStack item_stack_none(void) {
    ItemStack s;
    memset(&s, 0, sizeof(s));
    s.type = ITEM_NONE;
    return s;
}

int item_max_durability(ItemType type, int level);

int wand_max_charges(ItemType type, int level);

void item_stack_init(ItemStack *stack, ItemType type, int quantity);
void item_stack_init_start(ItemStack *stack, ItemType type, int quantity);

void item_fix(ItemStack *stack);
void item_polish(ItemStack *stack);
 
void item_upgrade(ItemStack *stack);
void item_degrade(ItemStack *stack);

ItemUseResult item_use(ItemStack *stack);
 
void item_identify(ItemStack *stack);
void item_register_use(ItemStack *stack);

//temporary bullshit variant for using consumable items:
typedef enum {
    ITEM_USE_FAIL,
    ITEM_CONSUME_POTION,
    ITEM_CONSUME_FOOD,
    ITEM_USE_CONSUMED,
    ITEM_CONSUME_SCROLL,
} ItemConsumeResult;

ItemConsumeResult item_consume(ItemStack *stack);

/* stats related stuff */
int weapon_str_req(ItemStack *w);
float weapon_acu(ItemStack *w);
float weapon_dly(ItemStack *w);

void weapon_min_max(ItemStack *w, int *out_min, int *out_max);
int weapon_average_damage(ItemStack *w);

int armor_str_req(ItemStack *a);
int armor_dr(ItemStack *stack);
int get_armor_tier(const ItemStack *stack);

extern const MissileWeaponDef *missile_def(ItemType type);

MissileSpin missile_spin_for(ItemType type);

struct Char;
void missile_weapon_proc(ItemType type, struct Char *defender, int damage);