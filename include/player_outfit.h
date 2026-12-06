#ifndef GUARD_PLAYER_OUTFIT_H
#define GUARD_PLAYER_OUTFIT_H

#include "constants/player_outfit.h"

// Recolors the player's outfit parts in an object palette that was just loaded.
void PlayerOutfit_PatchObjectPalette(u16 paletteTag, u8 paletteNum);
// Returns a recolored copy of the player's trainer pic palette, or pal unchanged.
const u16 *PlayerOutfit_GetTrainerPalette(const u16 *pal);
void RefreshPlayerOutfit(void);
void SetPlayerOutfitColor(void);

#endif // GUARD_PLAYER_OUTFIT_H
