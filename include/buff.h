#pragma once
#include "actor.h"

typedef struct Char Char;

typedef enum {
    BUFF_NONE = 0,
    BUFF_MIND_VISION,
    BUFF_LEVITATION,
    BUFF_BURNING,
    BUFF_POISON,
    BUFF_PARALYSIS,
    BUFF_HUNGER,
    BUFF_SLOW,
    BUFF_OOZE,
    BUFF_AMOK,
    BUFF_TERROR,
    BUFF_ROOTS,
    BUFF_INVISIBILITY,
    BUFF_SHADOWS,
    BUFF_WEAKNESS,
    BUFF_FROST,
    BUFF_BLINDNESS,
    BUFF_COMBO,
    BUFF_FURY,
    BUFF_HERBAL_HEALING,  /* Sungrass */
    BUFF_HERBAL_ARMOR,    /* Earthroot */
    BUFF_CHARM,
    BUFF_LIGHT,
    BUFF_CRIPPLE,
    BUFF_BARKSKIN,
    BUFF_GASES_IMMUNITY,
    BUFF_BLEEDING,
    BUFF_SNIPERS_MARK,
    //Damage deferred... SOME GLYPH BULLSHIT
    BUFF_VERTIGO,
    BUFF_RAGE,
    //MARKED FOR SACRIFICE
    
    BUFF_SLEEP,
    BUFF_REGENERATION,
    BUFF_HASTE,
    BUFF_AWARENESS,
    BUFF_TYPE_COUNT
} BuffType;

typedef struct Buff {
    Actor    base;
    BuffType type;
    Char    *target;
    float    duration;  /* countdown in Actor-clock units*/
    int      data;      /* generic payload slot — e.g. Charm's caster id would live here */
    int      anchor;    /* generic second payload slot — e.g. Herbal Healing/Armor's "must stay on this cell" pos */
    float    fx_timer;  /* ambient-particle phase/countdown */
} Buff;

#define BUFF_HP_CAP_SAFE(ht) ((ht) > 0 ? (ht) : 1)

typedef struct {
    int  (*on_attach)(Char *self, Buff *b);
    void (*on_detach)(Char *self, Buff *b);
    int  (*act)(Buff *self);
} BuffVTable;

#define MAX_CHAR_BUFFS 16

/* Constants for buffs*/
#define BURNING_DURATION 8.0f
#define FROST_DURATION   5.0f
#define CRIPPLE_DURATION 10.0f
#define BUFF_TERROR_DURATION 10.0f
#define LIGHT_DISTANCE   4
#define BLINDNESS_DISTANCE 3 
#define FURY_LEVEL       0.4f
#define SLEEP_SWS        1.5f
#define WEAKNESS_DURATION   40.0f
#define AWARENESS_DURATION  2.0f
#define REGENERATION_DELAY  10.0f
#define HUNGER_STEP      10.0f
#define HUNGER_HUNGRY    260.0f
#define HUNGER_STARVING  360.0f
#define LEVITATION_DURATION 20.0f
#define MIND_VISION_DURATION 20.0f
#define BUFF_GASES_IMMUNITY_DURATION 15.0f
#define INVISIBILITY_DURATION 15.0f
#define HERBAL_HEALING_STEP 5.0f  /* Sungrass.Health.STEP */

Buff *char_buff(Char *self, BuffType type);

void char_hunger_satisfy(Char *self, float energy);
int  char_hunger_is_starving(Char *self);
void char_barkskin_grant(Char *self, int level);
void char_poison_set(Char *self, float duration);
void char_bleeding_grant(Char *self, int level);
int  char_combo_hit(Char *self, Char *enemy, int damage);
int  char_consume_snipers_mark(Char *self, Char *target);
int char_is_charmed_by(Char *self, Char *ch);
int char_herbal_armor_absorb(Char *self, int damage);

Buff *char_apply_buff(Char *self, BuffType type, float duration);

void char_remove_buff(Char *self, Buff *buff);
void char_remove_buffs_of_type(Char *self, BuffType type);

void char_restore_buffs(Char *self);