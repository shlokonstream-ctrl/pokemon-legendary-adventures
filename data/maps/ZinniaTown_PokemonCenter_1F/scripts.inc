ZinniaTown_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ZinniaTown_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

ZinniaTown_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_ZINNIA_TOWN
	end

ZinniaTown_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_ZINNIA_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

@ The elder's instructions for the Hydreigon quest come from Shlok (pending).
ZinniaTown_PokemonCenter_1F_EventScript_Elder::
	msgbox ZinniaTown_PokemonCenter_1F_Text_Elder, MSGBOX_NPC
	end

ZinniaTown_PokemonCenter_1F_Text_Elder:
	.string "...$"
