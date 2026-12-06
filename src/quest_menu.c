// Quest Book screen (start menu "QUEST"). Shows the active quest's Pokémon as
// a blacked-out silhouette, its name hidden until the player has seen it, and
// the quest's instructions. Quest 1 (Hydreigon) text is Shlok's.
#include "global.h"
#include "bg.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "main.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "quest_menu.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "trainer_pokemon_sprites.h"
#include "window.h"
#include "constants/rgb.h"
#include "constants/songs.h"

enum { WIN_TITLE, WIN_INFO, WIN_INSTR };

static const struct BgTemplate sBgTemplates[] =
{
    { .bg = 0, .charBaseIndex = 1, .mapBaseIndex = 31, .screenSize = 0, .paletteMode = 0, .priority = 1, .baseTile = 0 },
};

static const struct WindowTemplate sWinTemplates[] =
{
    [WIN_TITLE] = { .bg = 0, .tilemapLeft = 1,  .tilemapTop = 1,  .width = 28, .height = 2, .paletteNum = 15, .baseBlock = 1 },
    [WIN_INFO]  = { .bg = 0, .tilemapLeft = 12, .tilemapTop = 4,  .width = 17, .height = 6, .paletteNum = 15, .baseBlock = 57 },
    [WIN_INSTR] = { .bg = 0, .tilemapLeft = 1,  .tilemapTop = 11, .width = 28, .height = 8, .paletteNum = 15, .baseBlock = 159 },
    DUMMY_WIN_TEMPLATE
};

static const u16 sBackdrop[] = {RGB(29, 27, 21)};
static const u8 sTextColors[] = {TEXT_COLOR_TRANSPARENT, TEXT_COLOR_DARK_GRAY, TEXT_COLOR_LIGHT_GRAY};

static const u8 sText_Title[] = _("QUEST BOOK");
static const u8 sText_NoQuest[] = _("No quests yet.");
static const u8 sText_Quest1[] = _("Quest 1");
static const u8 sText_Name1Hidden[] = _("Pokémon: ?????");
static const u8 sText_Name1[] = _("Pokémon: HYDREIGON");
static const u8 sText_InProgress[] = _("In progress");
static const u8 sText_Instr1[] = _("Instructions:\n"
                                   "Travel to Zinnia Town and talk to the\n"
                                   "elder in their Pokémon Centre for\n"
                                   "further instruction.");

static void MainCB2(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void VBlankCB(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

#define tSpriteId data[0]

static EWRAM_DATA bool8 sFromScript = FALSE;

// Script: fadescreen FADE_TO_BLACK / special OpenQuestBookFromScript / waitstate
void OpenQuestBookFromScript(void)
{
    sFromScript = TRUE;
    CleanupOverworldWindowsAndTilemaps();
    SetMainCallback2(CB2_OpenQuestMenu);
}

static void Task_QuestMenuExit(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        FreeAndDestroyMonPicSprite(gTasks[taskId].tSpriteId);
        FreeAllWindowBuffers();
        DestroyTask(taskId);
        if (sFromScript)
            SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
        else
            SetMainCallback2(CB2_ReturnToFieldWithOpenMenu);
        sFromScript = FALSE;
    }
}

static void Task_QuestMenuInput(u8 taskId)
{
    if (!gPaletteFade.active && (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON)))
    {
        PlaySE(SE_SELECT);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_QuestMenuExit;
    }
}

static void Print(u8 win, u8 y, const u8 *str)
{
    AddTextPrinterParameterized3(win, FONT_NORMAL, 0, y, sTextColors, TEXT_SKIP_DRAW, str);
}

void CB2_OpenQuestMenu(void)
{
    switch (gMain.state)
    {
    default:
    case 0:
        SetVBlankCallback(NULL);
        gMain.state++;
        break;
    case 1:
        DmaClearLarge16(3, (void *)(VRAM), VRAM_SIZE, 0x1000);
        DmaClear32(3, OAM, OAM_SIZE);
        DmaClear16(3, PLTT, PLTT_SIZE);
        SetGpuReg(REG_OFFSET_DISPCNT, 0);
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
        ChangeBgX(0, 0, BG_COORD_SET);
        ChangeBgY(0, 0, BG_COORD_SET);
        InitWindows(sWinTemplates);
        DeactivateAllTextPrinters();
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
        ShowBg(0);
        gMain.state++;
        break;
    case 2:
        ResetPaletteFade();
        ScanlineEffect_Stop();
        ResetTasks();
        ResetSpriteData();
        FreeAllSpritePalettes();
        LoadPalette(sBackdrop, BG_PLTT_ID(0), sizeof(sBackdrop));
        LoadPalette(gStandardMenuPalette, BG_PLTT_ID(15), PLTT_SIZE_4BPP);
        gMain.state++;
        break;
    case 3:
    {
        u8 i, taskId = CreateTask(Task_QuestMenuInput, 0);
        for (i = WIN_TITLE; i <= WIN_INSTR; i++)
        {
            FillWindowPixelBuffer(i, PIXEL_FILL(0));
            PutWindowTilemap(i);
        }
        Print(WIN_TITLE, 0, sText_Title);
        gTasks[taskId].tSpriteId = SPRITE_NONE;
        if (VarGet(VAR_QUEST_STATE) == 0)
        {
            Print(WIN_INFO, 0, sText_NoQuest);
        }
        else
        {
            u16 spriteId, pal, j;
            Print(WIN_INFO, 0, sText_Quest1);
            Print(WIN_INFO, 16, FlagGet(FLAG_QUEST1_POKEMON_SEEN) ? sText_Name1 : sText_Name1Hidden);
            Print(WIN_INFO, 32, sText_InProgress);
            Print(WIN_INSTR, 0, sText_Instr1);
            spriteId = CreateMonPicSprite(SPECIES_HYDREIGON, FALSE, 0, TRUE, 52, 52, 0, TAG_NONE);
            gTasks[taskId].tSpriteId = spriteId;
            if (spriteId != 0xFFFF && !FlagGet(FLAG_QUEST1_POKEMON_SEEN))
            {
                // Blacked-out silhouette: every non-transparent colour becomes near black.
                pal = OBJ_PLTT_ID(gSprites[spriteId].oam.paletteNum);
                for (j = 1; j < 16; j++)
                    gPlttBufferUnfaded[pal + j] = gPlttBufferFaded[pal + j] = RGB(3, 2, 4);
            }
        }
        for (i = WIN_TITLE; i <= WIN_INSTR; i++)
            CopyWindowToVram(i, COPYWIN_FULL);
        gMain.state++;
        break;
    }
    case 4:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        SetVBlankCallback(VBlankCB);
        SetMainCallback2(MainCB2);
        break;
    }
}
