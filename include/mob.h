#pragma once
#include "mob_db.h"

typedef struct Mob {
    Char base;

    MobKind    kind;
    MobStats   stats; //MOB_DB[kind] 

    MobAiState state;
    Char      *target;
    int        dest;
    int        enemy_seen;
    int        alerted;

    int        alert_icon;   /* show alert icon for one mob turn */
    int        enraged;      /* Brute/Shielded: latched once HP < HT / stats.enrage_hp_div */

    int        generation;   /* Swarm.generation: bumped on each split, used by its dropLoot() odds */

    Facing       facing;
    MobAnimState anim;
    int          frame;
    float        frame_clock;
    int          anim_done;
} Mob;

void mob_play_anim(Mob *m, MobAnimState anim);
void mob_animate_all(float dt); /*mirrors player_animate() */

void mob_beckon(Mob *m, int cell);

void mob_set_depth(int depth);
int  mob_current_depth(void);

Mob *mob_spawn(MobKind kind, int pos, Char *target);   /* uses mob_set_depth()'s depth */

int mob_spawn_random(Level *lvl, MobKind kind, int count, Char *target);
int mob_spawn_random_no_target(Level *lvl, MobKind kind, int count);

void mob_spawn_initial(Level *lvl);

void mob_unload_all(void);
void mob_clear_all(void);

int  mob_count(void);
Mob *mob_at_index(int i); 

#define MAX_LEVEL_MOBS 8

typedef struct {
    Mob mobs[MAX_LEVEL_MOBS];
    int count;
} MobPool;

void mob_set_pool(MobPool *pool);
void mob_restore_grid(void);

void mob_restore_targets(Char *player);

void mob_set_hero(Char *hero);

void mob_set_kill_reward_hook(void (*fn)(Char *killer, int xp));

void mob_set_fog(const uint8_t *visible);

void mob_respawn_init(void);
void mob_respawn_stop(void);