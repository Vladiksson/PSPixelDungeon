#include "plant.h"
#include "item_spawn.h"
#include "level_utils.h"
#include "player.h"

Plant *level_plant_at(Level *lvl, int cell) {
    for (int i = 0; i < lvl->num_plants; i++) {
        if (lvl->plants[i].pos == cell) return &lvl->plants[i];
    }
    return NULL;
}

void level_plant_uproot(Level *lvl, int cell) {
    for (int i = 0; i < lvl->num_plants; i++) {
        if (lvl->plants[i].pos == cell) {
            lvl->plants[i] = lvl->plants[--lvl->num_plants];
            return;
        }
    }
}

int level_plant_add(Level *lvl, int cell, PlantType type) {
    if (level_plant_at(lvl, cell)) {
        level_plant_uproot(lvl, cell);
    }
    if (lvl->num_plants >= MAX_LEVEL_PLANTS) return 0;

    Plant *p = &lvl->plants[lvl->num_plants++];
    p->type = type;
    p->pos  = cell;
    return 1;
}

static void plant_wither(Level *lvl, int pos) {
    level_plant_uproot(lvl, pos);

    if (lvl->fog.visible[pos]) {
        /* CellEmitter.get(pos).burst(LeafParticle.GENERAL, 6) — the
           TRAIL_FOLIAGE case was already wired up for exactly this. */
        Point c = idx_to_xy(pos);
        for (int i = 0; i < 6; i++) {
            float x = (c.x + rng_float()) * (float)TILE_SIZE_MIN;
            float y = (c.y + rng_float()) * (float)TILE_SIZE_MIN;
            particle_emit_wand_trail(lvl, TRAIL_FOLIAGE, x, y, i);
        }
    }

    /* Not ported: Plant.wither()'s Warden-only 1-in-5 bonus seed/dewdrop
       drop — it needs the weighted random-item generator and the
       Dewdrop item, neither of which is among the files given here. */
}

static void plant_base_activate(Level *lvl, int pos, Char *ch) {
    if (ch && ch->kind == CHAR_KIND_HERO) {
        Player *p = (Player *)ch;
        if (p->sub_class == HERO_SUB_WARDEN) {
            char_barkskin_grant(ch, ch->HT / 3);
        }
    }
    plant_wither(lvl, pos);
}

static int plant_fadeleaf_cell(Level *lvl) {
    for (int tries = 0; tries < 30; tries++) {
        int cell = random_passable_in_box(lvl, 1, 1, LEVEL_W - 1, LEVEL_H - 1, 0);
        if (cell == lvl->entrance || cell == lvl->exit) continue;
        if (char_find_at(cell) != NULL) continue;
        return cell;
    }
    return -1;
}

static void plant_rotberry_reseed(Level *lvl, int pos) {
    Heap *h = level_heap_at(lvl, pos);
    if (!h) h = level_create_heap(lvl, pos, HEAP_NORMAL);
    if (!h) return;

    ItemStack stack;
    item_stack_init_start(&stack, ITEM_SEED_ROTBERRY, 1);
    heap_add_stack(h, stack);
}

static void plant_type_activate(Level *lvl, PlantType type, int pos, Char *ch) {
    switch (type) {

    case PLANT_FIREBLOOM:
        blob_seed(pos, 2, BLOB_FIRE);
        break;

    case PLANT_ICECAP:
        freezing_affect(pos);
        for (int i = 0; i < 8; i++) {
            int n = neighbour_idx(pos, DX[i], DY[i]);
            if (n >= 0 && !blocks_light(lvl, n)) freezing_affect(n);
        }
        break;

    case PLANT_SORROWMOSS:
        if (ch) {
            /*TODO Poison.durationFactor() is always 1 here - Resistance isn't ported */
            char_poison_set(ch, 4.0f); // 4.0f + (float)lvl->depth / 2.0f
        }
        break;

    case PLANT_DREAMWEED:
        if (ch) blob_seed(pos, 400, BLOB_CONFUSION_GAS);
        break;

    case PLANT_SUNGRASS: {
        if (!ch) break;
        int already = char_buff(ch, BUFF_HERBAL_HEALING) != NULL;
        Buff *b = char_apply_buff(ch, BUFF_HERBAL_HEALING, -1.0f);
        if (b && !already) b->anchor = pos;
        break;
    }

    case PLANT_EARTHROOT: {
        if (!ch) break;
        int already = char_buff(ch, BUFF_HERBAL_ARMOR) != NULL;
        Buff *b = char_apply_buff(ch, BUFF_HERBAL_ARMOR, -1.0f);
        if (b) {
            if (!already) b->anchor = pos;
            b->data = ch->HT;
        }
        break;
    }

    case PLANT_FADELEAF: {
        if (!ch) break;
        int dst = plant_fadeleaf_cell(lvl);
        if (dst >= 0) char_move(ch, lvl, dst);
        break;
    }

    case PLANT_ROTBERRY:
        blob_seed(pos, 100, BLOB_TOXIC_GAS);
        plant_rotberry_reseed(lvl, pos);
        if (ch) char_apply_buff(ch, BUFF_ROOTS, ACTOR_TICK * 3.0f);
        break;

    default:
        break;
    }
}

void level_plant_press(Level *lvl, int cell, Char *ch) {
    Plant *p = level_plant_at(lvl, cell);
    if (!p) return;

    PlantType type = p->type;
    int       pos  = p->pos;

    plant_base_activate(lvl, pos, ch);
    plant_type_activate(lvl, type, pos, ch);
}

int plant_from_seed(Level *lvl, int cell, ItemType seed_type) {
    if (lvl->map[cell] == TILE_ALCHEMY || cell_pit(lvl, cell)) {
        return 0;
    }
    return level_plant_add(lvl, cell, seed_to_plant(seed_type));
}