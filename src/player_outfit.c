#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_weather.h"
#include "palette.h"
#include "sprite.h"
#include "player_outfit.h"
#include "constants/event_objects.h"
#include "constants/rgb.h"

extern const u16 gTrainerPalette_Brendan[];
extern const u16 gTrainerPalette_May[];

// Palette slots for each recolorable part, per palette. The bag's pixels were
// split from the hat's green onto their own slots; the hat keeps slots 10/11.
struct OutfitSlots
{
    u8 bagLight, bagDark;
    u8 hatLight, hatDark;
};

static const struct OutfitSlots sBrendanObjectSlots  = { 7, 6, 10, 11 };
static const struct OutfitSlots sMayObjectSlots      = { 6, 4, 10, 11 };
static const struct OutfitSlots sBrendanTrainerSlots = { 7, 3, 10, 11 };
static const struct OutfitSlots sMayTrainerSlots     = { 6, 3, 10, 11 };

struct OutfitColor
{
    u16 light;
    u16 dark;
};

// OUTFIT_COLOR_DEFAULT is unused: the default keeps the palette's own greens.
static const struct OutfitColor sOutfitColors[OUTFIT_COLOR_COUNT] =
{
    [OUTFIT_COLOR_BLUE]   = { RGB2(12, 18, 31), RGB2( 5,  9, 23) },
    [OUTFIT_COLOR_RED]    = { RGB2(31, 12, 11), RGB2(22,  5,  5) },
    [OUTFIT_COLOR_YELLOW] = { RGB2(31, 28,  8), RGB2(25, 19,  2) },
    [OUTFIT_COLOR_PINK]   = { RGB2(31, 17, 25), RGB2(25,  9, 18) },
    [OUTFIT_COLOR_PURPLE] = { RGB2(21, 13, 29), RGB2(13,  6, 21) },
    [OUTFIT_COLOR_BLACK]  = { RGB2( 9,  9, 11), RGB2( 3,  3,  5) },
    [OUTFIT_COLOR_WHITE]  = { RGB2(30, 30, 31), RGB2(21, 22, 25) },
};

static EWRAM_DATA u16 sTrainerPaletteBuffer[16] = {0};

static u32 GetPartColor(u32 shift)
{
    u32 color = (VarGet(VAR_PLAYER_OUTFIT) >> shift) & OUTFIT_COLOR_MASK;
    return color < OUTFIT_COLOR_COUNT ? color : OUTFIT_COLOR_DEFAULT;
}

// Recolors the outfit slots in a 16-color palette. Writes go to both buffers
// when unfaded/faded are given (live palette RAM), or to dest only.
static void RecolorPalette(u16 *dest, u16 *faded, const struct OutfitSlots *slots)
{
    u32 bag = GetPartColor(OUTFIT_BAG_COLOR_SHIFT);
    u32 hat = GetPartColor(OUTFIT_HAT_COLOR_SHIFT);

    if (bag != OUTFIT_COLOR_DEFAULT)
    {
        dest[slots->bagLight] = sOutfitColors[bag].light;
        dest[slots->bagDark] = sOutfitColors[bag].dark;
        if (faded != NULL)
        {
            faded[slots->bagLight] = sOutfitColors[bag].light;
            faded[slots->bagDark] = sOutfitColors[bag].dark;
        }
    }
    if (hat != OUTFIT_COLOR_DEFAULT)
    {
        dest[slots->hatLight] = sOutfitColors[hat].light;
        dest[slots->hatDark] = sOutfitColors[hat].dark;
        if (faded != NULL)
        {
            faded[slots->hatLight] = sOutfitColors[hat].light;
            faded[slots->hatDark] = sOutfitColors[hat].dark;
        }
    }
}

void PlayerOutfit_PatchObjectPalette(u16 paletteTag, u8 paletteNum)
{
    u32 base;

    if (paletteNum >= 16)
        return;
    base = OBJ_PLTT_ID(paletteNum);
    if (paletteTag == OBJ_EVENT_PAL_TAG_BRENDAN && gSaveBlock2Ptr->playerGender == MALE)
        RecolorPalette(&gPlttBufferUnfaded[base], &gPlttBufferFaded[base], &sBrendanObjectSlots);
    else if (paletteTag == OBJ_EVENT_PAL_TAG_MAY && gSaveBlock2Ptr->playerGender == FEMALE)
        RecolorPalette(&gPlttBufferUnfaded[base], &gPlttBufferFaded[base], &sMayObjectSlots);
}

const u16 *PlayerOutfit_GetTrainerPalette(const u16 *pal)
{
    const struct OutfitSlots *slots;

    if (pal == gTrainerPalette_Brendan && gSaveBlock2Ptr->playerGender == MALE)
        slots = &sBrendanTrainerSlots;
    else if (pal == gTrainerPalette_May && gSaveBlock2Ptr->playerGender == FEMALE)
        slots = &sMayTrainerSlots;
    else
        return pal;

    CpuCopy16(pal, sTrainerPaletteBuffer, sizeof(sTrainerPaletteBuffer));
    RecolorPalette(sTrainerPaletteBuffer, NULL, slots);
    return sTrainerPaletteBuffer;
}

// Special: reload the player's overworld palette after a wardrobe change.
void RefreshPlayerOutfit(void)
{
    u16 tag = gSaveBlock2Ptr->playerGender == MALE ? OBJ_EVENT_PAL_TAG_BRENDAN : OBJ_EVENT_PAL_TAG_MAY;
    u8 paletteNum = IndexOfSpritePaletteTag(tag);

    if (paletteNum == 0xFF)
        return;
    PatchObjectPalette(tag, paletteNum);
    UpdateSpritePaletteWithWeather(paletteNum, FALSE);
}

// Special: VAR_0x8004 = OUTFIT_PART_*, VAR_0x8005 = OUTFIT_COLOR_*
void SetPlayerOutfitColor(void)
{
    u32 shift = gSpecialVar_0x8004 == OUTFIT_PART_HAT ? OUTFIT_HAT_COLOR_SHIFT : OUTFIT_BAG_COLOR_SHIFT;
    u16 outfit = VarGet(VAR_PLAYER_OUTFIT);

    if (gSpecialVar_0x8005 >= OUTFIT_COLOR_COUNT)
        return;
    outfit &= ~(OUTFIT_COLOR_MASK << shift);
    outfit |= gSpecialVar_0x8005 << shift;
    VarSet(VAR_PLAYER_OUTFIT, outfit);
    RefreshPlayerOutfit();
}
