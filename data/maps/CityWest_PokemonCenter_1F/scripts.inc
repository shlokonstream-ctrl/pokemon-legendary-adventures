@ City (name pending). NPC lines are placeholders until Shlok writes them.

CityWest_PokemonCenter_1F_MapScripts::
	.byte 0

CityWest_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_CITY_WEST_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

CityWest_PokemonCenter_1F_EventScript_Npc01::
	msgbox CityWest_PokemonCenter_1F_Text_Npc01, MSGBOX_NPC
	end

CityWest_PokemonCenter_1F_EventScript_Npc02::
	msgbox CityWest_PokemonCenter_1F_Text_Npc02, MSGBOX_NPC
	end

CityWest_PokemonCenter_1F_EventScript_Npc03::
	msgbox CityWest_PokemonCenter_1F_Text_Npc03, MSGBOX_NPC
	end

CityWest_PokemonCenter_1F_Text_Npc01:
	.string "(LINE)$"

CityWest_PokemonCenter_1F_Text_Npc02:
	.string "(LINE)$"

CityWest_PokemonCenter_1F_Text_Npc03:
	.string "(LINE)$"
