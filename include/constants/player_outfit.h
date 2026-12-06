#ifndef GUARD_CONSTANTS_PLAYER_OUTFIT_H
#define GUARD_CONSTANTS_PLAYER_OUTFIT_H

// VAR_PLAYER_OUTFIT bit layout
#define OUTFIT_BAG_COLOR_SHIFT  0
#define OUTFIT_HAT_COLOR_SHIFT  4
#define OUTFIT_COLOR_MASK       0xF

// Outfit parts (VAR_0x8004 for special SetPlayerOutfitColor)
#define OUTFIT_PART_BAG  0
#define OUTFIT_PART_HAT  1

// Colors (VAR_0x8005 for special SetPlayerOutfitColor)
#define OUTFIT_COLOR_DEFAULT  0 // original green
#define OUTFIT_COLOR_BLUE     1
#define OUTFIT_COLOR_RED      2
#define OUTFIT_COLOR_YELLOW   3
#define OUTFIT_COLOR_PINK     4
#define OUTFIT_COLOR_PURPLE   5
#define OUTFIT_COLOR_BLACK    6
#define OUTFIT_COLOR_WHITE    7
#define OUTFIT_COLOR_COUNT    8

#endif // GUARD_CONSTANTS_PLAYER_OUTFIT_H
