@ Grandpa's house deep in the forest: his old base of operations, with a
@ big berry farm, pens for his farm Pokemon and a lab on the side.
@ Layout is built from the General + Petalburg tilesets.

GrandpasForest_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GrandpasForest_OnTransition
	.byte 0

@ The north exit opens once the lab assistant takes the player out for the
@ catching tutorial.
GrandpasForest_OnTransition:
	call_if_eq VAR_GRANDPAS_LAB_STATE, 0, GrandpasForest_EventScript_CloseNorth
	call_if_ne VAR_GRANDPAS_LAB_STATE, 0, GrandpasForest_EventScript_OpenNorth
	end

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
