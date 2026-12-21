#include "item.h"
#include "item_generator.h"
#include "rng.h"

void generate_ring(ItemStack *stack) {
    int lvl = rng_range(1,3);

    if (rng_int(100) < 30) {
        stack->level -= lvl;
        stack->cursed = 1;
    } else {
        stack->level += lvl;
        stack->cursed = 0;
    }
    item_fix(stack);
    stack->usages_to_id  = ITEM_RING_TICKS_TO_KNOW;
}

/* common part Weapon.random() and Armor.random() */
static void roll_upgrade_or_curse(ItemStack *stack) {
    if (rng_float() < 0.4f) {
        int n = 1;
        if (rng_int(3) == 0) {
            n++;
            if (rng_int(3) == 0) {
                n++;
            }
        }
        if (rng_int(2) == 0) {
            item_upgrade(stack);
        } else {
            item_degrade(stack);
            stack->cursed = 1;
        }
    }
}
 
void generate_weapon(ItemStack *stack) {
    roll_upgrade_or_curse(stack);
    stack->usages_to_id  = ITEM_WEAPON_USAGES_TO_KNOW;
}
 
void generate_armor(ItemStack *stack) {
    roll_upgrade_or_curse(stack);
    stack->usages_to_id  = ITEM_ARMOR_USAGES_TO_KNOW;
    /* Armor.random() also rolls a 1-in-10 chance to inscribe() a
       random glyph. There's no glyph/enchantment system on
       ItemStack yet (same gap as Weapon's enchantments) */
}
 
void generate_wand(ItemStack *stack) {
    if (rng_float() < 0.5f) {
        item_upgrade(stack);
        if (rng_float() < 0.15f) {
            item_upgrade(stack);
        }
    }
    stack->usages_to_id  = ITEM_WAND_USAGES_TO_KNOW;
}
 
/* ══════════════════════════════════════════════════════════
   RANDOM ITEM SELECTION  —  Generator.random() / Category.prob
   ══════════════════════════════════════════════════════════ */
static float gCategoryWeight[ITEMCAT_COUNT];
static int   gCategoryWeightReady = 0;

void item_generator_reset(void) {
    for (int c = 0; c < ITEMCAT_COUNT; c++)
        gCategoryWeight[c] = SPAWN_CATEGORY_WEIGHT[c];
    gCategoryWeightReady = 1;
}

static void ensure_category_weight_ready(void) {
    if (!gCategoryWeightReady) item_generator_reset();
}

static int int_abs(int x) { return x < 0 ? -x : x; }

static ItemType random_item_weighted(ItemCategory cat) {
    float total = 0.0f;
    for (int t = 0; t < ITEM_TYPE_COUNT; t++)
        if (ITEM_DB[t].cat == cat) total += SPAWN_ITEM_WEIGHT[t];
 
    if (total <= 0.0f)
        return ITEM_NONE;
 
    float roll = rng_float() * total;
    for (int t = 0; t < ITEM_TYPE_COUNT; t++) {
        if (ITEM_DB[t].cat != cat) continue;
        if (roll < SPAWN_ITEM_WEIGHT[t]) return (ItemType)t;
        roll -= SPAWN_ITEM_WEIGHT[t];
    }

    for (int t = ITEM_TYPE_COUNT - 1; t >= 0; t--)
        if (ITEM_DB[t].cat == cat && SPAWN_ITEM_WEIGHT[t] > 0.0f) return (ItemType)t;
    return ITEM_NONE;
}

static ItemType random_armor_type(void) {
    ItemType t1 = random_item_weighted(ITEMCAT_ARMOR);
    ItemType t2 = random_item_weighted(ITEMCAT_ARMOR);
    if (t1 == ITEM_NONE) return t2;
    if (t2 == ITEM_NONE) return t1;

    int cur_str = item_current_str();
    ItemStack a1, a2;
    item_stack_init(&a1, t1, 1);
    item_stack_init(&a2, t2, 1);

    int d1 = int_abs(cur_str - armor_str_req(&a1));
    int d2 = int_abs(cur_str - armor_str_req(&a2));
    return (d1 < d2) ? t1 : t2;
}

static ItemType random_weapon_type(void) {
    ItemType t1 = random_item_weighted(ITEMCAT_WEAPON);
    ItemType t2 = random_item_weighted(ITEMCAT_WEAPON);
    if (t1 == ITEM_NONE) return t2;
    if (t2 == ITEM_NONE) return t1;

    int cur_str = item_current_str();
    ItemStack w1, w2;
    item_stack_init(&w1, t1, 1);
    item_stack_init(&w2, t2, 1);

    int d1 = int_abs(cur_str - weapon_str_req(&w1));
    int d2 = int_abs(cur_str - weapon_str_req(&w2));
    return (d1 < d2) ? t1 : t2;
}

ItemType random_item_of_category(ItemCategory cat) {
    ensure_category_weight_ready();
    gCategoryWeight[cat] /= 2.0f;

    switch (cat) {
        case ITEMCAT_ARMOR:  return random_armor_type();
        case ITEMCAT_WEAPON: return random_weapon_type();
        default:              return random_item_weighted(cat);
    }
}

ItemType random_item(void) {
    ensure_category_weight_ready();
    float total = 0.0f;
    for (int c = 0; c < ITEMCAT_COUNT; c++) total += gCategoryWeight[c];
    float roll = rng_float() * total;
    for (int c = 0; c < ITEMCAT_COUNT; c++) {
        if (roll < gCategoryWeight[c]) {
            ItemType t = random_item_of_category((ItemCategory)c);
            return (t == ITEM_NONE) ? ITEM_GOLD : t;
        }
        roll -= gCategoryWeight[c];
    }
    return ITEM_GOLD;
}
 
int gold_amount(int depth) {
    int d = depth + 1;
    return rng_range(20 + d * 10, 40 + d * 20);
}
