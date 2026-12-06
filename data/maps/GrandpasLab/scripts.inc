@ The lab beside Grandpa's house. Until the first quest is done only one
@ assistant is here. He gives 20 Poke Balls, takes the player north for the
@ Skitty catching tutorial (see GrandpasForest_North), gives the Pokedex
@ there, then the player picks a starter from five Poke Balls here.
@ Assistant lines are Shlok's. VAR_GRANDPAS_LAB_STATE is described in vars.h.

GrandpasLab_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GrandpasLab_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, GrandpasLab_OnFrame
	.byte 0

GrandpasLab_OnTransition:
	setflag FLAG_HIDE_LAB_WORKERS
	call_if_ge VAR_GRANDPAS_LAB_STATE, 6, GrandpasLab_EventScript_ShowWorkers
	setflag FLAG_HIDE_LAB_STARTER_BALLS
	call_if_eq VAR_GRANDPAS_LAB_STATE, 3, GrandpasLab_EventScript_ShowBalls
	call_if_eq VAR_GRANDPAS_LAB_STATE, 4, GrandpasLab_EventScript_ShowBalls
	clearflag FLAG_HIDE_LAB_ASSISTANT
	call_if_eq VAR_GRANDPAS_LAB_STATE, 1, GrandpasLab_EventScript_HideAssistant
	call_if_eq VAR_GRANDPAS_LAB_STATE, 2, GrandpasLab_EventScript_HideAssistant
	end

GrandpasLab_EventScript_ShowWorkers::
	clearflag FLAG_HIDE_LAB_WORKERS
	return

GrandpasLab_EventScript_ShowBalls::
	clearflag FLAG_HIDE_LAB_STARTER_BALLS
	return

GrandpasLab_EventScript_HideAssistant::
	setflag FLAG_HIDE_LAB_ASSISTANT
	return

GrandpasLab_OnFrame:
	map_script_2 VAR_GRANDPAS_LAB_STATE, 3, GrandpasLab_EventScript_Surprise
	.2byte 0

GrandpasLab_EventScript_Surprise::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox GrandpasLab_Text_FivePokemon, MSGBOX_DEFAULT
	closemessage
	setvar VAR_GRANDPAS_LAB_STATE, 4
	releaseall
	end

GrandpasLab_EventScript_Worker1::
	msgbox GrandpasLab_Text_Worker, MSGBOX_NPC
	end

GrandpasLab_EventScript_Worker2::
	msgbox GrandpasLab_Text_Worker, MSGBOX_NPC
	end

GrandpasLab_EventScript_Assistant::
	lock
	faceplayer
	goto_if_eq VAR_GRANDPAS_LAB_STATE, 0, GrandpasLab_EventScript_Start
	goto_if_eq VAR_GRANDPAS_LAB_STATE, 4, GrandpasLab_EventScript_PickReminder
	goto_if_eq VAR_GRANDPAS_LAB_STATE, 3, GrandpasLab_EventScript_PickReminder
	msgbox GrandpasLab_Text_HelpJourney, MSGBOX_DEFAULT
	release
	end

GrandpasLab_EventScript_PickReminder::
	msgbox GrandpasLab_Text_FivePokemon, MSGBOX_DEFAULT
	release
	end

GrandpasLab_EventScript_Start::
	msgbox GrandpasLab_Text_ReadyForLegacy, MSGBOX_DEFAULT
	msgbox GrandpasLab_Text_NeedTheseFirst, MSGBOX_DEFAULT
	giveitem ITEM_POKE_BALL, 20
	msgbox GrandpasLab_Text_FirstLearnCatching, MSGBOX_DEFAULT
	closemessage
	setvar VAR_GRANDPAS_LAB_STATE, 1
	warp MAP_GRANDPAS_FOREST_NORTH, 25, 15
	waitstate
	release
	end

GrandpasLab_EventScript_BallGrowlithe::
	lock
	goto_if_ne VAR_GRANDPAS_LAB_STATE, 4, GrandpasLab_EventScript_NotThisOne
	showmonpic SPECIES_GROWLITHE, 10, 3
	msgbox GrandpasLab_Text_WantGrowlithe, MSGBOX_YESNO
	hidemonpic
	goto_if_eq VAR_RESULT, NO, GrandpasLab_EventScript_NotThisOne
	setvar VAR_0x8009, SPECIES_GROWLITHE
	goto GrandpasLab_EventScript_TakeStarter

GrandpasLab_EventScript_BallWooper::
	lock
	goto_if_ne VAR_GRANDPAS_LAB_STATE, 4, GrandpasLab_EventScript_NotThisOne
	showmonpic SPECIES_WOOPER, 10, 3
	msgbox GrandpasLab_Text_WantWooper, MSGBOX_YESNO
	hidemonpic
	goto_if_eq VAR_RESULT, NO, GrandpasLab_EventScript_NotThisOne
	setvar VAR_0x8009, SPECIES_WOOPER
	goto GrandpasLab_EventScript_TakeStarter

GrandpasLab_EventScript_BallShinx::
	lock
	goto_if_ne VAR_GRANDPAS_LAB_STATE, 4, GrandpasLab_EventScript_NotThisOne
	showmonpic SPECIES_SHINX, 10, 3
	msgbox GrandpasLab_Text_WantShinx, MSGBOX_YESNO
	hidemonpic
	goto_if_eq VAR_RESULT, NO, GrandpasLab_EventScript_NotThisOne
	setvar VAR_0x8009, SPECIES_SHINX
	goto GrandpasLab_EventScript_TakeStarter

GrandpasLab_EventScript_BallSandile::
	lock
	goto_if_ne VAR_GRANDPAS_LAB_STATE, 4, GrandpasLab_EventScript_NotThisOne
	showmonpic SPECIES_SANDILE, 10, 3
	msgbox GrandpasLab_Text_WantSandile, MSGBOX_YESNO
	hidemonpic
	goto_if_eq VAR_RESULT, NO, GrandpasLab_EventScript_NotThisOne
	setvar VAR_0x8009, SPECIES_SANDILE
	goto GrandpasLab_EventScript_TakeStarter

GrandpasLab_EventScript_BallPikipek::
	lock
	goto_if_ne VAR_GRANDPAS_LAB_STATE, 4, GrandpasLab_EventScript_NotThisOne
	showmonpic SPECIES_PIKIPEK, 10, 3
	msgbox GrandpasLab_Text_WantPikipek, MSGBOX_YESNO
	hidemonpic
	goto_if_eq VAR_RESULT, NO, GrandpasLab_EventScript_NotThisOne
	setvar VAR_0x8009, SPECIES_PIKIPEK
	goto GrandpasLab_EventScript_TakeStarter

GrandpasLab_EventScript_NotThisOne::
	release
	end

GrandpasLab_EventScript_TakeStarter::
	givemon VAR_0x8009, 5
	bufferspeciesname STR_VAR_1, VAR_0x8009
	playfanfare MUS_OBTAIN_ITEM
	message GrandpasLab_Text_ReceivedStarter
	waitmessage
	waitfanfare
	setvar VAR_GRANDPAS_LAB_STATE, 5
	setflag FLAG_HIDE_LAB_STARTER_BALLS
	removeobject LOCALID_GRANDPAS_LAB_BALL_GROWLITHE
	removeobject LOCALID_GRANDPAS_LAB_BALL_WOOPER
	removeobject LOCALID_GRANDPAS_LAB_BALL_SHINX
	removeobject LOCALID_GRANDPAS_LAB_BALL_SANDILE
	removeobject LOCALID_GRANDPAS_LAB_BALL_PIKIPEK
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GrandpasLab_EventScript_StarterDone
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
GrandpasLab_EventScript_StarterDone::
	release
	end

GrandpasLab_Text_ReadyForLegacy:
	.string "I see that you are ready to take\non your grandpa's legacy. I shall\phelp you with your journey.$"

GrandpasLab_Text_NeedTheseFirst:
	.string "Here, you will need these first.$"

GrandpasLab_Text_FirstLearnCatching:
	.string "So the first thing you need to\nlearn is how to catch a Pokémon.\pSince you worked at the PokéMart,\nyou know you have to use a Poké\pBall. But how do you use it?$"

GrandpasLab_Text_FivePokemon:
	.string "These are 5 Pokémon that your\ngrandpa had caught in his last\pjourney. You can choose any one of\nthem to accompany you on your\pjourney.$"

GrandpasLab_Text_HelpJourney:
	.string "I shall help you with your\njourney.$"

GrandpasLab_Text_Worker:
	.string "...$"

GrandpasLab_Text_ReceivedStarter:
	.string "{PLAYER} received {STR_VAR_1}!$"

GrandpasLab_Text_WantGrowlithe:
	.string "Do you want Growlithe, the\nFire-type Pokémon?$"

GrandpasLab_Text_WantWooper:
	.string "Do you want Wooper, the Water-type\nPokémon?$"

GrandpasLab_Text_WantShinx:
	.string "Do you want Shinx, the\nElectric-type Pokémon?$"

GrandpasLab_Text_WantSandile:
	.string "Do you want Sandile, the\nGround-type Pokémon?$"

GrandpasLab_Text_WantPikipek:
	.string "Do you want Pikipek, the\nFlying-type Pokémon?$"

