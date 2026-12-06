#ifndef GUARD_PLAYER_OUTFIT_H
#define GUARD_PLAYER_OUTFIT_H

#include "constants/player_outfit.h"

// Recolors the player's outfit parts in an object palette that was just loaded.
void PlayerOutfit_PatchObjectPalette(u16 paletteTag, u8 paletteNum);
void RefreshPlayerOutfit(void);

#endif // GUARD_PLAYER_OUTFIT_H
