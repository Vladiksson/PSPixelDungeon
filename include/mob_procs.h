#pragma once
#include "mob.h"

/* attackProc() */
int  mobproc_vampiric(Mob *self, Char *enemy, int dmg);       /* Bat: heals for the damage dealt */

/* defenseProc() */
int  mobproc_acid_reflect(Mob *self, Char *attacker, int dmg); /* Acidic: 0..dmg of acid back at the attacker */
int  mobproc_swarm_split(Mob *self, Char *attacker, int dmg);  /* Swarm: splits in two */
int  mobproc_spawn_larva(Mob *self, Char *attacker, int dmg);  /* Yog: a Larva next to it, every hit */

/* die() */
void mobproc_drop_gnoll     (Mob *self, void *src, DamageSource src_type);
void mobproc_drop_crab      (Mob *self, void *src, DamageSource src_type);
void mobproc_drop_swarm     (Mob *self, void *src, DamageSource src_type);
void mobproc_skeleton_burst (Mob *self, void *src, DamageSource src_type);
void mobproc_drop_skeleton  (Mob *self, void *src, DamageSource src_type);
void mobproc_skeleton_die   (Mob *self, void *src, DamageSource src_type);
void mobproc_drop_thief     (Mob *self, void *src, DamageSource src_type);
void mobproc_drop_shaman    (Mob *self, void *src, DamageSource src_type);
void mobproc_drop_bat       (Mob *self, void *src, DamageSource src_type);
void mobproc_drop_brute     (Mob *self, void *src, DamageSource src_type);
void mobproc_drop_spinner   (Mob *self, void *src, DamageSource src_type);
void mobproc_drop_elemental (Mob *self, void *src, DamageSource src_type);
void mobproc_drop_monk      (Mob *self, void *src, DamageSource src_type);
void mobproc_drop_warlock   (Mob *self, void *src, DamageSource src_type);
void mobproc_drop_succubus  (Mob *self, void *src, DamageSource src_type);
void mobproc_drop_eye       (Mob *self, void *src, DamageSource src_type);
void mobproc_drop_scorpio   (Mob *self, void *src, DamageSource src_type);
void mobproc_drop_goo       (Mob *self, void *src, DamageSource src_type);
void mobproc_drop_dm300     (Mob *self, void *src, DamageSource src_type);
void mobproc_drop_tengu     (Mob *self, void *src, DamageSource src_type);
void mobproc_drop_king      (Mob *self, void *src, DamageSource src_type);
void mobproc_drop_yog       (Mob *self, void *src, DamageSource src_type);
void mobproc_drop_fetid_rat (Mob *self, void *src, DamageSource src_type);
void mobproc_drop_piranha   (Mob *self, void *src, DamageSource src_type);

/* add(Buff) — runs after the generic Amok/Terror/Sleep handling */
void mobproc_elemental_frost(Mob *self, Buff *buff);           /* Elemental: Frost hurts it */

/* ranged_check() */
int mobproc_ranged_check_los(Mob *self, Char *enemy, Level *lvl);
int mobproc_eye_ranged_check(Mob *self, Char *enemy, Level *lvl);
int mobproc_scorpio_ranged_check(Mob *self, Char *enemy, Level *lvl);

/* ranged_attack() */
int mobproc_shaman_bolt(Mob *self, Char *enemy, Level *lvl);       /* lightning bolt, 2..11, x1.5 in water */
int mobproc_warlock_bolt(Mob *self, Char *enemy, Level *lvl);      /* shadow bolt, 12..17, 50% Weakness (hero only) */
int mobproc_eye_gaze(Mob *self, Char *enemy, Level *lvl);          /* deathgaze: hits EVERY char along the beam */
int mobproc_burningfist_bolt(Mob *self, Char *enemy, Level *lvl);  /* Yog's fist: plain ranged damageRoll() */
int mobproc_scorpio_bolt(Mob *self, Char *enemy, Level *lvl);
int mobproc_tengu_bolt(Mob *self, Char *enemy, Level *lvl);