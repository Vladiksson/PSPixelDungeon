#include "item.h"
#include "item_generator.h"
#include "item_spawn.h"
#include "level_rooms.h"

/* ══════════════════════════════════════════════════════════
   HEAP
   ══════════════════════════════════════════════════════════ */
Heap *level_create_heap(Level *lvl, int pos, HeapType type) {
    if (lvl->num_heaps >= MAX_LEVEL_ITEMS)
        return NULL;
    Heap *h = &lvl->heaps[lvl->num_heaps++];
    h->type   = type;
    h->count  = 0;
    h->pos    = pos;
    h->active = 1;
    return h;
}

Heap *level_heap_at(Level *lvl, int pos) {
    for (int i = 0; i < lvl->num_heaps; i++) {
        Heap *h = &lvl->heaps[i];

        if (h->active && h->pos == pos)
            return h;
    }
    return NULL;
}

int heap_add_stack(Heap *heap, ItemStack stack) {
    if (ITEM_DB[stack.type].stackable) {
        for (int i = 0; i < heap->count; i++) {
            if (heap->items[i].type == stack.type) {
                heap->items[i].quantity += stack.quantity;
                return 1;
            }
        }
    }
    if (heap->count >= MAX_HEAP_ITEMS)
        return 0;
 
    heap->items[heap->count] = stack;
    heap->count++;
    return 1;
}
 
int heap_add_item(Heap *heap, ItemType type, int quantity) {
    ItemStack stack;
    item_stack_init(&stack, type, quantity);
    return heap_add_stack(heap, stack);
}


/*═══════════════════════════════════════════════════════════════
    Item spawning
═══════════════════════════════════════════════════════════════*/
Heap *spawn_item(Level *lvl, int idx, int depth, ItemType type) {
    if (type < 0 || type >= ITEM_TYPE_COUNT)
        return NULL;

    Heap *heap = level_heap_at(lvl, idx);
    if (!heap) {
        heap = level_create_heap(lvl, idx, HEAP_NORMAL);
        if (!heap)
            return NULL;
    }
    if (!heap_add_item(heap, type, (type == ITEM_GOLD) ? gold_amount(depth) : 1))
        return NULL;
    return heap;
}
 
Heap *spawn_random_item(Level *lvl, int idx, int depth) {
    return spawn_item(lvl, idx, depth, random_item());
}
 
Heap *spawn_random_item_of_category(Level *lvl, int idx, int depth, ItemCategory cat) {
    return spawn_item(lvl, idx, depth, random_item_of_category(cat));
}
 
Heap *spawn_item_heap(Level *lvl, int idx, int depth, ItemType type, HeapType heap_type){
    Heap *heap = spawn_item(lvl, idx, depth, type);
    if (heap) heap->type = heap_type;
    return heap;
}
 
Heap *spawn_item_amount_heap(Level *lvl, int idx, int depth, ItemType type, int amount, HeapType heap_type){
    if (type < 0 || type >= ITEM_TYPE_COUNT)
        return NULL;

    Heap *heap = level_heap_at(lvl, idx);
    if (!heap) {
        heap = level_create_heap(lvl, idx, heap_type);
        if (!heap)
            return NULL;
    } else {
        heap->type = heap_type;
    }
    int quantity = (amount > 0) ? amount : 1;
    if (!heap_add_item(heap, type, quantity))
        return NULL;
    return heap;
}
 
Heap *spawn_random_item_of_category_heap(Level *lvl, int idx, int depth, ItemCategory cat, HeapType heap_type){
    Heap *heap = spawn_random_item_of_category(lvl, idx, depth, cat);
    if (heap) heap->type = heap_type;
    return heap;
}

/*═══════════════════════════════════════════════════════════════
    Level item pool
═══════════════════════════════════════════════════════════════*/
void level_add_item_to_spawn(Level *lvl, ItemType type) {
    if (lvl->num_items_to_spawn >= MAX_ITEMS_TO_SPAWN)
        return;
 
    lvl->items_to_spawn[lvl->num_items_to_spawn++] = type;
}
 
int level_take_spawn_item(Level *lvl, ItemType *out) {
    if (lvl->num_items_to_spawn == 0)
        return 0;
 
    if (rng_int(lvl->num_items_to_spawn + 1) == 0)
        return 0;
 
    int i = rng_int(lvl->num_items_to_spawn);
    *out = lvl->items_to_spawn[i];
    lvl->items_to_spawn[i] =
        lvl->items_to_spawn[--lvl->num_items_to_spawn];
    return 1;
}
/* ══════════════════════════════════════════════════════════
   LEVEL POPULATION  —  called once, at the end of level_generate
   ══════════════════════════════════════════════════════════ */
void level_spawn_items(Level *lvl, int depth) {
    int target = 3;

    while (target < MAX_LEVEL_ITEMS && rng_float() < 0.4f) {
        target++;
    }

    int attempts = 0;
    while (lvl->num_heaps < target && attempts < 200) {
        attempts++;

        int idx = rng_range(0, LEVEL_SIZE - 1);

        if (!tile_free_for_item(lvl, idx) || tile_in_shop(lvl, idx))
            continue;

        spawn_random_item(lvl, idx, depth);
    }

    attempts = 0;

    while (lvl->num_items_to_spawn > 0 && attempts < 200) {
        int idx = rng_range(0, LEVEL_SIZE - 1);

        attempts++;

        if (!tile_free_for_item(lvl, idx) || tile_in_shop(lvl, idx))
            continue;

        ItemType type;

        if (!level_take_spawn_item(lvl, &type))
            continue;

        if (ITEM_DB[type].cat == ITEMCAT_KEY) { //STUPID FIX OF SPAWNING KEYS IN LOCKED ROOMS
            int blocked = 0;

            for (int i = 0; i < lvl->num_rooms; i++) {
                Room *room = &lvl->rooms[i];

                if (room_inside(room, idx) && room_has_closed_door(lvl, room)) { 
                    blocked = 1;
                    break;
                }
            }

            if (blocked) {
                level_add_item_to_spawn(lvl, type);
                continue;
            }
        }

        spawn_item(lvl, idx, depth, type);
    }
}

void item_queue_guaranteed_drops(Level *lvl, int depth) {
    level_add_item_to_spawn(lvl, random_item_of_category(ITEMCAT_FOOD));

    if (item_pos_needed(depth)) {
        level_add_item_to_spawn(lvl, ITEM_POTION_STRENGTH);
        item_mark_pos_dropped();
    }
    if (item_sou_needed(depth)) {
        level_add_item_to_spawn(lvl, ITEM_SCROLL_UPGRADE);
        item_mark_sou_dropped();
    }
    if (item_soe_needed(depth)) {
        level_add_item_to_spawn(lvl, ITEM_SCROLL_ENCHANTMENT);
        item_mark_soe_dropped();
    }
}