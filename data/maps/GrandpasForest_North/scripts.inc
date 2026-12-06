@ Meadow north of Grandpa's property. The lab assistant brings the player
@ here for the catching tutorial (VAR_GRANDPAS_LAB_STATE 1-2). Lines are Shlok's.

GrandpasForest_North_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GrandpasForest_North_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, GrandpasForest_North_OnFrame
	.byte 0

GrandpasForest_North_OnTransition:
	setflag FLAG_HIDE_NORTH_ASSISTANT
	setflag FLAG_HIDE_TUTORIAL_SKITTY
	call_if_eq VAR_GRANDPAS_LAB_STATE, 1, GrandpasForest_North_EventScript_ShowTutorial
	call_if_eq VAR_GRANDPAS_LAB_STATE, 2, GrandpasForest_North_EventScript_ShowTutorial
	end

GrandpasForest_North_EventScript_ShowTutorial::
	clearflag FLAG_HIDE_NORTH_ASSISTANT
	clearflag FLAG_HIDE_TUTORIAL_SKITTY
	return

GrandpasForest_North_OnFrame:
	map_script_2 VAR_GRANDPAS_LAB_STATE, 1, GrandpasForest_North_EventScript_Explain
	.2byte 0

GrandpasForest_North_EventScript_Explain::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox GrandpasForest_North_Text_GoTowardsIt, MSGBOX_DEFAULT
	closemessage
	setvar VAR_GRANDPAS_LAB_STATE, 2
	releaseall
	end

GrandpasForest_North_EventScript_Assistant::
	lock
	faceplayer
	msgbox GrandpasForest_North_Text_GoTowardsIt, MSGBOX_DEFAULT
	release
	end

GrandpasForest_North_EventScript_SkittyBattle::
	lockall
	goto_if_ne VAR_GRANDPAS_LAB_STATE, 2, GrandpasForest_North_EventScript_ReleaseAll
	playse SE_PIN
	applymovement LOCALID_TUTORIAL_SKITTY, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_TUTORIAL_SKITTY, Common_Movement_Delay48
	waitmovement 0
	special SavePlayerParty
	givemon SPECIES_PIKACHU, 5
	setflag FLAG_TUTORIAL_GUARANTEED_CATCH
	setwildbattle SPECIES_SKITTY, 4
	dowildbattle
	clearflag FLAG_TUTORIAL_GUARANTEED_CATCH
	specialvar VAR_RESULT, GetBattleOutcome
	copyvar VAR_0x8008, VAR_RESULT
	special LoadPlayerParty
	goto_if_ne VAR_0x8008, B_OUTCOME_CAUGHT, GrandpasForest_North_EventScript_NotCaught
	setflag FLAG_HIDE_TUTORIAL_SKITTY
	removeobject LOCALID_TUTORIAL_SKITTY
	msgbox GrandpasForest_North_Text_WellDone, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message GrandpasForest_North_Text_ReceivedPokedex
	waitmessage
	waitfanfare
	setflag FLAG_SYS_POKEDEX_GET
	special SetUnlockedPokedexFlags
	msgbox GrandpasForest_North_Text_ThisIsAPokedex, MSGBOX_DEFAULT
	msgbox GrandpasForest_North_Text_LetsGoToLab, MSGBOX_DEFAULT
	closemessage
	setvar VAR_GRANDPAS_LAB_STATE, 3
	setflag FLAG_HIDE_NORTH_ASSISTANT
	warp MAP_GRANDPAS_LAB, 6, 7
	waitstate
	releaseall
	end

GrandpasForest_North_EventScript_NotCaught::
	msgbox GrandpasForest_North_Text_GoTowardsIt, MSGBOX_DEFAULT
	releaseall
	end

GrandpasForest_North_EventScript_ReleaseAll::
	releaseall
	end

GrandpasForest_North_Text_GoTowardsIt:
	.string "See that Pokémon? Go towards it.\nOnce it notices you, you will have\pto battle and weaken it. After\nthat, throw the Poké Ball from\pyour Bag on it and you will catch\nit. You can use my Pikachu to\pcatch it.$"

GrandpasForest_North_Text_WellDone:
	.string "Well done, {PLAYER}! Now that you\nhave caught your first Pokémon,\pyou will need to log it in\nsomething. We will let Skitty go\pnow. You will find more in the\nwild later.$"

GrandpasForest_North_Text_ReceivedPokedex:
	.string "{PLAYER} received the Pokédex!$"

GrandpasForest_North_Text_ThisIsAPokedex:
	.string "This is a Pokédex. Your grandpa\nused to call it a journal. This is\pwhere you will find details of the\nPokémon you catch or see, one by\pone.$"

GrandpasForest_North_Text_LetsGoToLab:
	.string "Let's go to the lab. I have a\nsurprise for you.$"


@ Grandpa's Dragonite (the Dratini from the flashback). Can't be caught.
GrandpasForest_North_EventScript_Dragonite::
	lock
	faceplayer
	playmoncry SPECIES_DRAGONITE, CRY_MODE_NORMAL
	waitmoncry
	random 2
	goto_if_eq VAR_RESULT, 1, GrandpasForest_North_EventScript_DragoniteMiss
	msgbox GrandpasForest_North_Text_DragoniteGrown, MSGBOX_DEFAULT
	release
	end

GrandpasForest_North_EventScript_DragoniteMiss::
	msgbox GrandpasForest_North_Text_DragoniteMiss, MSGBOX_DEFAULT
	release
	end

GrandpasForest_North_Text_DragoniteGrown:
	.string "{PLAYER}: I saw you when you were just\n"
	.string "a Dratini, look at how big you have\l"
	.string "grown.$"

GrandpasForest_North_Text_DragoniteMiss:
	.string "{PLAYER}: You also miss Grandpa,\n"
	.string "me too.$"
