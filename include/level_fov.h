#pragma once
#include "level_geometry.h"

void fog_update(Level *lvl, int idx, int radius);
void fog_map_all(Level *lvl);

void fog_clear_mind_vision(Level *lvl);
void fog_see(Level *lvl, int cell);