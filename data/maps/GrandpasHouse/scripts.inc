@ Grandpa's old house, where his things were left for the player.
@ Stand-in map (reuses the House1 layout). What happens here is still to
@ come from Shlok.

GrandpasHouse_MapScripts::
	.byte 0

@ Keeps the player inside until we know what happens next.
GrandpasHouse_EventScript_NotLeavingYet::
	lockall
	msgbox GrandpasHouse_Text_NotLeavingYet, MSGBOX_DEFAULT
	applymovement LOCALID_PLAYER, GrandpasHouse_Movement_StepBack
	waitmovement 0
	releaseall
	end

GrandpasHouse_Movement_StepBack:
	walk_up
	step_end

GrandpasHouse_Text_NotLeavingYet:
	.string "(LINE: not leaving yet)\n"
	.string "Placeholder.$"
