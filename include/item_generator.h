#pragma once 

void generate_ring(ItemStack *stack);
void generate_weapon(ItemStack *stack);
void generate_armor(ItemStack *stack);
void generate_wand(ItemStack *stack);
 
void item_generator_reset(void);

ItemType random_item_of_category(ItemCategory cat);
ItemType random_item(void);
int gold_amount(int depth);

void item_economy_reset(void); 

int  item_current_str(void);

int  item_pos_needed(int depth);
int  item_sou_needed(int depth);
int  item_soe_needed(int depth);
void item_mark_pos_dropped(void);
void item_mark_sou_dropped(void);
void item_mark_soe_dropped(void);

int  item_dew_vial_available(void);
void item_dew_vial_mark_spawned(void);