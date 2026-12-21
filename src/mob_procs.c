#include "mob_procs.h"
#include "level_geometry.h"
#include "item_wand.h"
#include "item_generator.h"
#include "item_spawn.h"
#include "player.h"

/* ══════════════════════════════════════════════════════════
   attackProc()
   ══════════════════════════════════════════════════════════ */

/* Bat.attackProc(): reg = min(damage, HT - HP); HP += reg */
int mobproc_vampiric(Mob *self, Char *enemy, int dmg) {
    (void)enemy;
    Char *c = &self->base;
    int heal = c->HT - c->HP;
    if (heal > dmg) heal = dmg;
    if (heal > 0) c->HP += heal;
    return dmg;
}

/* ══════════════════════════════════════════════════════════
   defenseProc()
   ══════════════════════════════════════════════════════════ */

/* Acidic.defenseProc(): enemy.damage(Random.IntRange(0, damage), this) */
int mobproc_acid_reflect(Mob *self, Char *attacker, int dmg) {
    int splash = rng_range(0, dmg);
    if (splash > 0) char_damage(attacker, splash, &self->base, DMGSRC_ACID);
    return dmg;
}

int mobproc_swarm_split(Mob *self, Char *attacker, int dmg) {
    (void)attacker;
    Char *c = &self->base;
    if (c->HP < dmg + 2) return dmg;                        /* HP >= damage + 2 */

    int cell = random_free_neighbour(c->pos, 0);            /* pos +-1, +-WIDTH */
    if (cell < 0) return dmg;

    Mob *clone = mob_spawn(MOB_SWARM, cell, NULL);          /* NULL: it picks its own enemy, like source */
    if (!clone) return dmg;                                 /* MobPool full */

    clone->generation = self->generation + 1;               /* split(): clone.generation = generation + 1 */

    Level *lvl = char_active_level();
    if (lvl && lvl->map[cell] == TILE_DOOR) lvl->map[cell] = TILE_OPEN_DOOR;   /* Door.enter() */

    clone->base.HP = (c->HP - dmg) / 2;
    c->HP -= clone->base.HP;                                /* the damage itself lands after this proc */
    clone->state = MOB_HUNTING;
    actor_spend(&clone->base.base, 1.0f);      /* GameScene.add(clone, SPLIT_DELAY) */

    /* split(): the clone inherits Burning, and Poison for 2 more turns */
    if (char_buff(c, BUFF_BURNING)) char_apply_buff(&clone->base, BUFF_BURNING, BURNING_DURATION);
    if (char_buff(c, BUFF_POISON)) {
        Buff *p = char_apply_buff(&clone->base, BUFF_POISON, 0.0f);
        if (p) p->duration = 2.0f;
    }
    return dmg;
}

/* Yog.defenseProc(): a Larva on a random free cell around it, every hit */
int mobproc_spawn_larva(Mob *self, Char *attacker, int dmg) {
    (void)attacker;
    int cell = random_free_neighbour(self->base.pos, 1);
    if (cell >= 0) mob_spawn(MOB_YOG_LARVA, cell, NULL);
    return dmg;
}

/* ══════════════════════════════════════════════════════════
   die()
   ══════════════════════════════════════════════════════════ */
static void mob_drop_item(Mob *self, ItemType type) {
    Level *lvl = char_active_level();
    if (!lvl) return;
    if (!hero_receive_kill_loot(self->target)) return;

    spawn_item(lvl, self->base.pos, mob_current_depth(), type);
}

static void mob_drop_category(Mob *self, ItemCategory cat) {
    Level *lvl = char_active_level();
    if (!lvl) return;
    if (!hero_receive_kill_loot(self->target)) return;

    spawn_random_item_of_category(lvl, self->base.pos, mob_current_depth(), cat);
}

/* Gnoll: loot = Gold.class, lootChance = 0.5 */
void mobproc_drop_gnoll(Mob *self, void *src, DamageSource src_type) {
    (void)src; (void)src_type;
    if (rng_float() < 0.5f) mob_drop_item(self, ITEM_GOLD);
}

/* Crab: loot = new MysteryMeat(), lootChance = 0.167 */
void mobproc_drop_crab(Mob *self, void *src, DamageSource src_type) {
    (void)src; (void)src_type;
    if (rng_float() < 0.167f) mob_drop_item(self, ITEM_MYSTERY_MEAT);
}

/* Swarm: loot = new PotionOfHealing(), but dropLoot() is overridden outright:
   `Random.Int(5 * (generation + 1)) == 0` -- longer chains of splits drop less often. */
void mobproc_drop_swarm(Mob *self, void *src, DamageSource src_type) {
    (void)src; (void)src_type;
    if (rng_int(5 * (self->generation + 1)) == 0) mob_drop_item(self, ITEM_POTION_HEALING);
}


/* Skeleton.die(): everything alive around it takes damageRoll() minus a roll of its dr/2 */
void mobproc_skeleton_burst(Mob *self, void *src, DamageSource src_type) {
    (void)src; (void)src_type;
    Char *c = &self->base;
    for (int i = 0; i < 8; i++) {
        Char *ch = char_find_at(neighbour_idx(c->pos, DX[i], DY[i]));
        if (ch && char_is_alive(ch)) {
            int dmg = c->vt->damage_roll(c) - rng_range(0, ch->vt->dr(ch) / 2);
            if (dmg < 0) dmg = 0;
            char_damage(ch, dmg, c, DMGSRC_CHAR);
        }
    }
}
/* Skeleton.dropLoot() override: roll 3 random weapons, keep the lowest level() of the
   three (so an unenchanted/cursed one is favoured over an enchanted one), 1-in-5. */
void mobproc_drop_skeleton(Mob *self, void *src, DamageSource src_type) {
    (void)src; (void)src_type;
    if (!hero_receive_kill_loot(self->target)) return;

    if (rng_int(5) != 0) return;

    ItemType t0 = random_item_of_category(ITEMCAT_WEAPON);
    if (t0 == ITEM_NONE) return;

    ItemStack best;
    item_stack_init(&best, t0, 1);
    for (int i = 0; i < 2; i++) {
        ItemType t = random_item_of_category(ITEMCAT_WEAPON);
        if (t == ITEM_NONE) continue;
        ItemStack cand;
        item_stack_init(&cand, t, 1);
        if (cand.level < best.level) best = cand;
    }

    Level *lvl = char_active_level();
    if (!lvl) return;
    Heap *heap = level_heap_at(lvl, self->base.pos);
    if (!heap) heap = level_create_heap(lvl, self->base.pos, HEAP_NORMAL);
    if (heap) heap_add_stack(heap, best);
}

void mobproc_skeleton_die(Mob *self, void *src, DamageSource src_type) {
    mobproc_skeleton_burst(self, src, src_type);
    mobproc_drop_skeleton(self, src, src_type);
}

/* Thief (and Bandit, which inherits it unchanged): loot = RingOfHaggler.class, 1%.
   TODO: ALWAYS DROP STOLEN ITEM*/
void mobproc_drop_thief(Mob *self, void *src, DamageSource src_type) {
    (void)src; (void)src_type;
    if (rng_float() < 0.01f) mob_drop_item(self, ITEM_RING_HAGGLER);
}

/* Shaman: loot = Category.SCROLL, lootChance = 0.33 */
void mobproc_drop_shaman(Mob *self, void *src, DamageSource src_type) {
    (void)src; (void)src_type;
    if (rng_float() < 0.33f) mob_drop_category(self, ITEMCAT_SCROLL);
}

/* Bat: loot = new PotionOfHealing(), lootChance = 0.125 */
void mobproc_drop_bat(Mob *self, void *src, DamageSource src_type) {
    (void)src; (void)src_type;
    if (rng_float() < 0.125f) mob_drop_item(self, ITEM_POTION_HEALING);
}

/* Brute (and Shielded, which inherits it unchanged): loot = Gold.class, lootChance = 0.5 */
void mobproc_drop_brute(Mob *self, void *src, DamageSource src_type) {
    (void)src; (void)src_type;
    if (rng_float() < 0.5f) mob_drop_item(self, ITEM_GOLD);
}

/* Spinner: loot = new MysteryMeat(), lootChance = 0.125 */
void mobproc_drop_spinner(Mob *self, void *src, DamageSource src_type) {
    (void)src; (void)src_type;
    if (rng_float() < 0.125f) mob_drop_item(self, ITEM_MYSTERY_MEAT);
}

/* Elemental: loot = new PotionOfLiquidFlame(), lootChance = 0.1 */
void mobproc_drop_elemental(Mob *self, void *src, DamageSource src_type) {
    (void)src; (void)src_type;
    if (rng_float() < 0.1f) mob_drop_item(self, ITEM_POTION_LIQUID_FLAME);
}

/* Monk (and Senior, which inherits it unchanged): loot = new Food(), lootChance = 0.083. */
void mobproc_drop_monk(Mob *self, void *src, DamageSource src_type) {
    (void)src; (void)src_type;
    if (rng_float() < 0.083f) mob_drop_item(self, ITEM_RATION);
}

/* Warlock: loot = Category.POTION, lootChance = 0.83 */
void mobproc_drop_warlock(Mob *self, void *src, DamageSource src_type) {
    (void)src; (void)src_type;
    if (rng_float() < 0.83f) mob_drop_category(self, ITEMCAT_POTION);
}

/* Succubus: loot = new ScrollOfLullaby(), lootChance = 0.05 */
void mobproc_drop_succubus(Mob *self, void *src, DamageSource src_type) {
    (void)src; (void)src_type;
    if (rng_float() < 0.05f) mob_drop_item(self, ITEM_SCROLL_LULLABY);
}

/* Eye: loot = new Dewdrop(), lootChance = 0.5 */
void mobproc_drop_eye(Mob *self, void *src, DamageSource src_type) {
    (void)src; (void)src_type;
    if (rng_float() < 0.5f) mob_drop_item(self, ITEM_DEWDROP);
}

/* Scorpio (and Acidic, which inherits it unchanged): dropLoot() override, ignoring its
   own loot/lootChance fields entirely: 1-in-8 Potion of Healing, else 1-in-6 Mystery Meat. */
void mobproc_drop_scorpio(Mob *self, void *src, DamageSource src_type) {
    (void)src; (void)src_type;
    if (!hero_receive_kill_loot(self->target)) return;

    if (rng_int(8) == 0) mob_drop_item(self, ITEM_POTION_HEALING);
    else if (rng_int(6) == 0) mob_drop_item(self, ITEM_MYSTERY_MEAT);
}

/* Goo (boss): loot = new LloydsBeacon(), lootChance = 0.333, plus die() always drops a Skeleton Key too. */
void mobproc_drop_goo(Mob *self, void *src, DamageSource src_type) {
    (void)src; (void)src_type;
    if (rng_float() < 0.333f) mob_drop_item(self, ITEM_BEACON);
    mob_drop_item(self, ITEM_KEY_SKELETON);
}

/* DM-300 (boss): loot = new RingOfThorns().random(), lootChance = 0.333, plus die() always drops a Skeleton Key too. */
void mobproc_drop_dm300(Mob *self, void *src, DamageSource src_type) {
    (void)src; (void)src_type;
    if (rng_float() < 0.333f) mob_drop_item(self, ITEM_RING_THORNS);
    mob_drop_item(self, ITEM_KEY_SKELETON);
}

/* Tengu (boss): die() always drops a Skeleton Key. */
void mobproc_drop_tengu(Mob *self, void *src, DamageSource src_type) {
    (void)src; (void)src_type;
    mob_drop_item(self, ITEM_KEY_SKELETON);
    mob_drop_item(self, ITEM_MASTERY); //REDO, ONE TIME DROP ---- AFTER OBTAINING IT'S THE STARTING ITEM
}

/* King of Dwarves (boss): die() always drops an Armor Kit and a Skeleton Key. */
void mobproc_drop_king(Mob *self, void *src, DamageSource src_type) {
    (void)src; (void)src_type;
    mob_drop_item(self, ITEM_KIT);
    mob_drop_item(self, ITEM_KEY_SKELETON);
}

/* Yog-Dzewa (boss): die() always drops a Skeleton Key.
   TODO: it also kills any of its two fists that are still alive when its body dies */
void mobproc_drop_yog(Mob *self, void *src, DamageSource src_type) {
    (void)src; (void)src_type;
    mob_drop_item(self, ITEM_KEY_SKELETON);
}

/* Fetid Rat (unique): die() always drops a Giant Rat Skull. */
void mobproc_drop_fetid_rat(Mob *self, void *src, DamageSource src_type) {
    (void)src; (void)src_type;
    mob_drop_item(self, ITEM_SKULL);
}

/* Piranha (unique): die() always drops a Mystery Meat. */
void mobproc_drop_piranha(Mob *self, void *src, DamageSource src_type) {
    (void)src; (void)src_type;
    mob_drop_item(self, ITEM_MYSTERY_MEAT);
}

/* ══════════════════════════════════════════════════════════
   add(Buff)
   ══════════════════════════════════════════════════════════ */

/* Elemental.add(): Frost does NormalIntRange(1, HT*2/3) first, then attaches as usual.
   (char_damage() leaves the Frost that is being applied alone, so it isn't cancelled.) */
void mobproc_elemental_frost(Mob *self, Buff *buff) {
    if (buff->type != BUFF_FROST) return;
    Char *c = &self->base;
    char_damage(c, (int)rng_normal_range(1, c->HT * 2 / 3), buff, DMGSRC_GENERIC);
}

/* ══════════════════════════════════════════════════════════
   ranged_check() / ranged_attack()
   ══════════════════════════════════════════════════════════ */
int mobproc_ranged_check_los(Mob *self, Char *enemy, Level *lvl) {
    return ballistica_cast(NULL, lvl, self->base.pos, enemy->pos, 0, 1) == enemy->pos;
}

/* Eye.canAttack(): hitChars=false, magic=true  */
int mobproc_eye_ranged_check(Mob *self, Char *enemy, Level *lvl) {
    Ballistica path;
    ballistica_cast(&path, lvl, self->base.pos, enemy->pos, 1, 0);
    for (int i = 1; i < path.distance; i++) {
        if (path.trace[i] == enemy->pos) return 1;
    }
    return 0;
}

int mobproc_scorpio_ranged_check(Mob *self, Char *enemy, Level *lvl) {
    if (cell_distance(self->base.pos, enemy->pos) <= 1) return 0;
    return ballistica_cast(NULL, lvl, self->base.pos, enemy->pos, 0, 1) == enemy->pos;
}

/* Shaman.zap(): Random.Int(2,12)  */
int mobproc_shaman_bolt(Mob *self, Char *enemy, Level *lvl) {
    Char *c = &self->base;

    int points[2] = { c->pos, enemy->pos };
    lightning_fx_start(points, 2);

    if (char_hit_roll(c, enemy, 1)) {
        int dmg = rng_range(2, 11);
        if (cell_liquid(lvl, enemy->pos) && !enemy->flying) {
            dmg = (int)(dmg * 1.5f);
        }
        char_damage(enemy, dmg, c, DMGSRC_LIGHTNING);

        for (int i = 0; i < 3; i++) particle_emit_spark(lvl, enemy->pos); 
    }
    /* miss: original floats the defense verb over the target -- presentation only */
    return 1;
}

/* Warlock.zap(): */
int mobproc_warlock_bolt(Mob *self, Char *enemy, Level *lvl) {
    Char *c = &self->base;

    if (char_hit_roll(c, enemy, 1)) {
        if (enemy->kind == CHAR_KIND_HERO && rng_int(2) == 0) {
            char_apply_buff(enemy, BUFF_WEAKNESS, WEAKNESS_DURATION);
        }

        int dmg = rng_range(12, 17);
        char_damage(enemy, dmg, c, DMGSRC_CHAR);

        wand_bolt_set_flying(ITEM_NONE);
        if (!missile_launch(self->base.pos, enemy->pos, ITEM_NONE, MISSILE_NO_SPIN, NULL, NULL)) {
            wand_bolt_clear();
        }
        for (int i = 0; i < 2; i++) 
            particle_emit_purple(lvl, enemy->pos);
    }
    return 1;
}

/* Eye.attack(): */
int mobproc_eye_gaze(Mob *self, Char *enemy, Level *lvl) {
    Char *c = &self->base;

    Ballistica path;
    int hit_cell = ballistica_cast(&path, lvl, c->pos, enemy->pos, 1, 0);
    ray_fx_start(c->pos, hit_cell);

    for (int i = 1; i < path.distance; i++) {
        Char *ch = char_find_at(path.trace[i]);
        if (!ch) continue;

        if (char_hit_roll(c, ch, 1)) {
            char_damage(ch, (int)rng_normal_range(14, 20), c, DMGSRC_CHAR);

            int bursts = rng_range(1, 2);
            for (int k = 0; k < bursts; k++) particle_emit_purple(lvl, path.trace[i]);
            /* original also: ch.sprite.flash(), and a death/game-over message if ch was the hero */
        }
        /* miss: original floats the defense verb over ch -- presentation only */
    }
    return 1;
}

/* Yog.BurningFist.attack(): */
int mobproc_burningfist_bolt(Mob *self, Char *enemy, Level *lvl) {
    (void)lvl;
    Char *c = &self->base;

    if (char_hit_roll(c, enemy, 1)) {
        char_damage(enemy, c->vt->damage_roll(c), c, DMGSRC_CHAR);
    }
    /* miss: original floats the defense verb over the target -- presentation only.
       NOT ported here: the rest of the Yog fight script (seeding fire in the fist's own 9
       neighbouring cells every turn, fist-count halving damage to Yog's body) -- that needs
       the arena/summon scripting the existing MOB_YOG comments already flag as separate work. */
    return 1;
}

int mobproc_scorpio_bolt(Mob *self, Char *enemy, Level *lvl) {
    (void)lvl;
    missile_launch(self->base.pos, enemy->pos, ITEM_DART, missile_spin_for(ITEM_DART), NULL, NULL);
    char_attack(&self->base, enemy);
    return 1;
}

int mobproc_tengu_bolt(Mob *self, Char *enemy, Level *lvl) {
    (void)lvl;
    missile_launch(self->base.pos, enemy->pos, ITEM_SHURIKEN, missile_spin_for(ITEM_SHURIKEN), NULL, NULL);
    char_attack(&self->base, enemy);
    return 1;
}