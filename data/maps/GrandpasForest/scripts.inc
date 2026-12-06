@ Grandpa's house deep in the forest: his old base of operations, with a
@ big berry farm, pens for his farm Pokemon and a lab on the side.
@ Layout is built from the General + Petalburg tilesets.

GrandpasForest_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GrandpasForest_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, GrandpasForest_OnFrame
	.byte 0

@ The north exit opens once the lab assistant takes the player out for the
@ catching tutorial.
GrandpasForest_OnTransition:
	call_if_eq VAR_GRANDPAS_LAB_STATE, 0, GrandpasForest_EventScript_CloseNorth
	call_if_ne VAR_GRANDPAS_LAB_STATE, 0, GrandpasForest_EventScript_OpenNorth
	setflag FLAG_HIDE_QUEST_ASSISTANT
	setflag FLAG_HIDE_FLY_DRAGONITE
	goto_if_ne VAR_GRANDPAS_LAB_STATE, 5, GrandpasForest_OnTransition_End
	goto_if_ne VAR_QUEST_STATE, 0, GrandpasForest_OnTransition_End
	clearflag FLAG_HIDE_QUEST_ASSISTANT
	setvar VAR_TEMP_1, 1
GrandpasForest_OnTransition_End:
	end

GrandpasForest_OnFrame:
	map_script_2 VAR_TEMP_1, 1, GrandpasForest_EventScript_FirstQuest
	.2byte 0

@ After the starter: a second lab assistant hands over the Quest Book and the
@ first quest (Hydreigon). Then Grandpa's Dragonite flies the player to
@ Zinnia Town. Lines are Shlok's.
GrandpasForest_EventScript_FirstQuest::
	lockall
	setvar VAR_TEMP_1, 0
	applymovement LOCALID_QUEST_ASSISTANT, GrandpasForest_Movement_AssistantUp
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox GrandpasForest_Text_QuestHi, MSGBOX_DEFAULT
	msgbox GrandpasForest_Text_QuestNeedThis, MSGBOX_DEFAULT
	giveitem ITEM_QUEST_BOOK
	playfanfare MUS_OBTAIN_ITEM
	message GrandpasForest_Text_GotRunningShoes
	waitfanfare
	waitbuttonpress
	setflag FLAG_RECEIVED_RUNNING_SHOES
	setflag FLAG_SYS_B_DASH
	msgbox GrandpasForest_Text_HowToRun, MSGBOX_DEFAULT
	setvar VAR_QUEST_STATE, 1
	closemessage
	fadescreen FADE_TO_BLACK
	special OpenQuestBookFromScript
	waitstate
	msgbox GrandpasForest_Text_QuestFindIt, MSGBOX_DEFAULT
	msgbox GrandpasForest_Text_QuestNowGo, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_HIDE_FLY_DRAGONITE
	addobject LOCALID_FLY_DRAGONITE
	applymovement LOCALID_FLY_DRAGONITE, GrandpasForest_Movement_DragoniteArrive
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	playmoncry SPECIES_DRAGONITE, CRY_MODE_NORMAL
	waitmoncry
	playse SE_M_FLY
	applymovement LOCALID_FLY_DRAGONITE, GrandpasForest_Movement_DragoniteTakeOff
	applymovement LOCALID_PLAYER, GrandpasForest_Movement_PlayerTakeOff
	waitmovement 0
	fadescreen FADE_TO_WHITE
	removeobject LOCALID_FLY_DRAGONITE
	setflag FLAG_HIDE_FLY_DRAGONITE
	removeobject LOCALID_QUEST_ASSISTANT
	setflag FLAG_HIDE_QUEST_ASSISTANT
	warpsilent MAP_ZINNIA_TOWN, 17, 16
	waitstate
	releaseall
	end

GrandpasForest_Movement_AssistantUp:
	walk_up
	walk_up
	walk_up
	step_end

GrandpasForest_Movement_DragoniteArrive:
	walk_fast_left
	walk_fast_left
	step_end

GrandpasForest_Movement_DragoniteTakeOff:
	jump_in_place_left
	step_end

GrandpasForest_Movement_PlayerTakeOff:
	jump_in_place_right
	step_end

GrandpasForest_Text_QuestHi:
	.string "Hi, {PLAYER}. I will guide you on what\n"
	.string "adventures your grandfather was on\l"
	.string "and what adventures await you.$"

GrandpasForest_Text_QuestNeedThis:
	.string "You will need this.$"

GrandpasForest_Text_QuestFindIt:
	.string "You have to find and catch this\n"
	.string "Pokémon near the cave system of\l"
	.string "Zinnia Town. It is a 3-headed Dark\l"
	.string "Pokémon that has been terrorizing\l"
	.string "the townspeople. Everything you need\l"
	.string "will be provided by the town's folk!$"

GrandpasForest_Text_GotRunningShoes:
	.string "{PLAYER} received the Running Shoes!$"

GrandpasForest_Text_HowToRun:
	.string "Hold the B Button to run.$"

GrandpasForest_Text_QuestNowGo:
	.string "Now go…$"

GrandpasForest_EventScript_CloseNorth::
	clearflag FLAG_HIDE_FOREST_NORTH_BLOCKER
	return

GrandpasForest_EventScript_OpenNorth::
	setflag FLAG_HIDE_FOREST_NORTH_BLOCKER
	return

GrandpasForest_EventScript_Pen_TAUROS::
	lock
	faceplayer
	playmoncry SPECIES_TAUROS, CRY_MODE_NORMAL
	msgbox GrandpasForest_Text_Pen_TAUROS, MSGBOX_DEFAULT
	waitmoncry
	release
	end

GrandpasForest_EventScript_Pen_TAUROS_PALDEA_COMBAT::
	lock
	faceplayer
	playmoncry SPECIES_TAUROS_PALDEA_COMBAT, CRY_MODE_NORMAL
	msgbox GrandpasForest_Text_Pen_TAUROS_PALDEA_COMBAT, MSGBOX_DEFAULT
	waitmoncry
	release
	end

GrandpasForest_EventScript_Pen_MAREEP::
	lock
	faceplayer
	playmoncry SPECIES_MAREEP, CRY_MODE_NORMAL
	msgbox GrandpasForest_Text_Pen_MAREEP, MSGBOX_DEFAULT
	waitmoncry
	release
	end

GrandpasForest_EventScript_Pen_WOOLOO::
	lock
	faceplayer
	playmoncry SPECIES_WOOLOO, CRY_MODE_NORMAL
	msgbox GrandpasForest_Text_Pen_WOOLOO, MSGBOX_DEFAULT
	waitmoncry
	release
	end

GrandpasForest_EventScript_Pen_SKIDDO::
	lock
	faceplayer
	playmoncry SPECIES_SKIDDO, CRY_MODE_NORMAL
	msgbox GrandpasForest_Text_Pen_SKIDDO, MSGBOX_DEFAULT
	waitmoncry
	release
	end

GrandpasForest_EventScript_Pen_LECHONK::
	lock
	faceplayer
	playmoncry SPECIES_LECHONK, CRY_MODE_NORMAL
	msgbox GrandpasForest_Text_Pen_LECHONK, MSGBOX_DEFAULT
	waitmoncry
	release
	end

GrandpasForest_Text_Pen_TAUROS:
	.string "TAUROS: Mooo!$"

GrandpasForest_Text_Pen_TAUROS_PALDEA_COMBAT:
	.string "TAUROS: Mooo!$"

GrandpasForest_Text_Pen_MAREEP:
	.string "MAREEP: Baa!$"

GrandpasForest_Text_Pen_WOOLOO:
	.string "WOOLOO: Baaa!$"

GrandpasForest_Text_Pen_SKIDDO:
	.string "SKIDDO: Meeeh!$"

GrandpasForest_Text_Pen_LECHONK:
	.string "LECHONK: Oink!$"

@ Paths out of the property, closed for now.
@ North leads to Grandpa's safari-style area (where his Pokemon live).
GrandpasForest_EventScript_NorthBlocker::
	msgbox GrandpasForest_Text_NorthBlocked, MSGBOX_NPC
	end

GrandpasForest_EventScript_NorthBlockerTrigger::
	lockall
	msgbox GrandpasForest_Text_NorthBlocked, MSGBOX_DEFAULT
	applymovement LOCALID_PLAYER, GrandpasForest_Movement_StepDown
	waitmovement 0
	releaseall
	end

GrandpasForest_EventScript_EastBlocker::
	msgbox GrandpasForest_Text_EastBlocked, MSGBOX_NPC
	end

GrandpasForest_EventScript_EastBlockerTrigger::
	lockall
	applymovement LOCALID_GRANDPAS_FOREST_EAST_BLOCKER, Common_Movement_FaceDown
	waitmovement 0
	msgbox GrandpasForest_Text_EastBlocked, MSGBOX_DEFAULT
	applymovement LOCALID_PLAYER, GrandpasForest_Movement_StepLeft
	waitmovement 0
	applymovement LOCALID_GRANDPAS_FOREST_EAST_BLOCKER, Common_Movement_FaceLeft
	waitmovement 0
	releaseall
	end

GrandpasForest_Movement_StepDown:
	walk_down
	step_end

GrandpasForest_Movement_StepLeft:
	walk_left
	step_end

GrandpasForest_Text_NorthBlocked:
	.string "Sorry, this path is closed for now.$"

GrandpasForest_Text_EastBlocked:
	.string "Sorry, you can't go this way yet.$"
