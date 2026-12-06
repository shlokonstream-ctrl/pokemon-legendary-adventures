#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "field_weather.h"
#include "palette.h"
#include "sprite.h"
#include "player_outfit.h"
#include "constants/event_objects.h"
#include "constants/rgb.h"

// Palette slots that hold only the bag's colors (split from the hat band).
#define BRENDAN_BAG_LIGHT 7
#define BRENDAN_BAG_DARK  6
#define MAY_BAG_LIGHT     6
#define MAY_BAG_DARK      4

// Writes both the unfaded and faded buffers, like LoadPalette does.
static void SetPaletteColor(u32 index, u16 color)
{
    gPlttBufferUnfaded[index] = color;
    gPlttBufferFaded[index] = color;
}

struct BagColor
{
    u16 light;
    u16 dark;
};

// Index BAG_COLOR_DEFAULT is unused: the default keeps the palette's own greens.
static const struct BagColor sBagColors[BAG_COLOR_COUNT] =
{
    [BAG_COLOR_BLUE]   = { RGB2(12, 18, 31), RGB2( 5,  9, 23) },
    [BAG_COLOR_RED]    = { RGB2(31, 12, 11), RGB2(22,  5,  5) },
    [BAG_COLOR_YELLOW] = { RGB2(31, 28,  8), RGB2(25, 19,  2) },
    [BAG_COLOR_PINK]   = { RGB2(31, 17, 25), RGB2(25,  9, 18) },
    [BAG_COLOR_PURPLE] = { RGB2(21, 13, 29), RGB2(13,  6, 21) },
    [BAG_COLOR_BLACK]  = { RGB2( 9,  9, 11), RGB2( 3,  3,  5) },
    [BAG_COLOR_WHITE]  = { RGB2(30, 30, 31), RGB2(21, 22, 25) },
};

void PlayerOutfit_PatchObjectPalette(u16 paletteTag, u8 paletteNum)
{
    u32 bag = VarGet(VAR_PLAYER_OUTFIT) & OUTFIT_BAG_COLOR_MASK;
    u32 base;

    if (paletteNum >= 16 || bag == BAG_COLOR_DEFAULT || bag >= BAG_COLOR_COUNT)
        return;

    base = OBJ_PLTT_ID(paletteNum);
    if (paletteTag == OBJ_EVENT_PAL_TAG_BRENDAN && gSaveBlock2Ptr->playerGender == MALE)
    {
        SetPaletteColor(base + BRENDAN_BAG_LIGHT, sBagColors[bag].light);
        SetPaletteColor(base + BRENDAN_BAG_DARK, sBagColors[bag].dark);
    }
    else if (paletteTag == OBJ_EVENT_PAL_TAG_MAY && gSaveBlock2Ptr->playerGender == FEMALE)
    {
        SetPaletteColor(base + MAY_BAG_LIGHT, sBagColors[bag].light);
        SetPaletteColor(base + MAY_BAG_DARK, sBagColors[bag].dark);
    }
}

// Special: reload the player's palette after a wardrobe change.
void RefreshPlayerOutfit(void)
{
    u16 tag = gSaveBlock2Ptr->playerGender == MALE ? OBJ_EVENT_PAL_TAG_BRENDAN : OBJ_EVENT_PAL_TAG_MAY;
    u8 paletteNum = IndexOfSpritePaletteTag(tag);

    if (paletteNum == 0xFF)
        return;
    PatchObjectPalette(tag, paletteNum);
    UpdateSpritePaletteWithWeather(paletteNum, FALSE);
}
