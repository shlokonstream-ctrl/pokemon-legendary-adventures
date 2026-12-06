@ Grandpa's house deep in the forest: his old base of operations, with a
@ big berry farm, pens for his farm Pokemon and a lab on the side.
@ Layout is built from the General + Petalburg tilesets.

GrandpasForest_MapScripts::
	.byte 0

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
