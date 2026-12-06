@ Grandpa's house deep in the forest: his old base of operations, with a
@ big berry farm and pens for his farm Pokemon. Layout built from the
@ General + Petalburg tilesets (see data/layouts/GrandpasForest).

GrandpasForest_MapScripts::
	.byte 0

GrandpasForest_EventScript_Tauros::
	lock
	faceplayer
	playmoncry SPECIES_TAUROS, CRY_MODE_NORMAL
	msgbox GrandpasForest_Text_Tauros, MSGBOX_DEFAULT
	waitmoncry
	release
	end

GrandpasForest_EventScript_Miltank::
	lock
	faceplayer
	playmoncry SPECIES_MILTANK, CRY_MODE_NORMAL
	msgbox GrandpasForest_Text_Miltank, MSGBOX_DEFAULT
	waitmoncry
	release
	end

GrandpasForest_Text_Tauros:
	.string "TAUROS: Mooo!$"

GrandpasForest_Text_Miltank:
	.string "MILTANK: Mooo…$"
